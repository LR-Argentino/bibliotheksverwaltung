#include <stdlib.h> // setenv und _putenv_s gehören nicht zum C++-Standard.

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <optional>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "TestFiles.hpp"
#include "bib/Logger.hpp"

namespace fs = std::filesystem;

namespace {
    using namespace std::chrono_literals;

    using Lines = std::vector<std::string>;

    Lines readLines(const fs::path& file) {
        std::ifstream in(file);
        Lines lines;
        for (std::string line; std::getline(in, line);) {
            lines.push_back(line);
        }
        return lines;
    }

    // Ohne Wert wird die Variable entfernt.
    void setVariable(const char* name, const std::optional<std::string>& value) {
#ifdef _WIN32
        // Ein leerer Wert entfernt die Variable unter Windows.
        _putenv_s(name, value.value_or("").c_str());
#else
        if (value) {
            setenv(name, value->c_str(), 1);
        } else {
            unsetenv(name);
        }
#endif
    }

    // Setzt BIB_LOG für einen Test und stellt danach den alten Wert wieder her.
    class ScopedLogVariable {
    public:
        explicit ScopedLogVariable(const std::optional<std::string>& value) {
            if (const char* old = std::getenv(name_)) {
                old_ = old;
            }
            setVariable(name_, value);
        }
        ~ScopedLogVariable() { setVariable(name_, old_); }

        ScopedLogVariable(const ScopedLogVariable&) = delete;
        ScopedLogVariable& operator=(const ScopedLogVariable&) = delete;

    private:
        static constexpr const char* name_ = "BIB_LOG";
        std::optional<std::string> old_;
    };

    class LoggerTest : public bib::test::TemporaryFolderTest {
    protected:
        const fs::path dataFolder_ = root_ / "bibliothek" / "daten";
        const fs::path logFile_ = root_ / "bibliothek" / "protokoll.log";
    };
}

TEST_F(LoggerTest, WritesOneLinePerCallWhenEnabled) {
    // Der Ordner „bibliothek“ fehlt noch, wie beim allerersten Start.
    bib::Logger logger(dataFolder_);
    logger.setEnabled(true);

    logger.log("Suche", 12, 345us);
    logger.log("Tagesbericht", 0, 2ms);

    EXPECT_EQ(readLines(logFile_), (Lines{
        "Suche: 12 Treffer, 345 us",
        "Tagesbericht: 0 Treffer, 2000 us",
    }));
}

TEST_F(LoggerTest, WritesNothingWhenDisabled) {
    bib::Logger logger(dataFolder_);
    logger.setEnabled(false);

    logger.log("Suche", 12, 345us);

    EXPECT_FALSE(fs::exists(logFile_));
}

TEST_F(LoggerTest, StopsWritingAfterBeingDisabled) {
    bib::Logger logger(dataFolder_);
    logger.setEnabled(true);
    logger.log("Suche", 1, 1us);

    logger.setEnabled(false);
    logger.log("Suche", 2, 2us);

    EXPECT_EQ(readLines(logFile_), (Lines{"Suche: 1 Treffer, 1 us"}));
}

TEST_F(LoggerTest, KeepsEntriesOfEarlierRuns) {
    for (int run = 0; run < 2; ++run) {
        bib::Logger logger(dataFolder_);
        logger.setEnabled(true);
        logger.log("Laden", 3, 10us);
    }

    EXPECT_EQ(readLines(logFile_).size(), 2u);
}

TEST_F(LoggerTest, WritesBesideDataFolderWithTrailingSeparator) {
    bib::Logger logger(dataFolder_ / "");
    logger.setEnabled(true);

    logger.log("Laden", 3, 10us);

    EXPECT_EQ(readLines(logFile_).size(), 1u);
}

TEST_F(LoggerTest, IgnoresUnwritableLogFile) {
    // Ein Ordner mit dem Namen der Logdatei verhindert das Schreiben.
    fs::create_directories(logFile_);
    bib::Logger logger(dataFolder_);
    logger.setEnabled(true);

    EXPECT_NO_THROW(logger.log("Suche", 1, 1us));
}

TEST_F(LoggerTest, IsEnabledAtStartByEnvironmentVariable) {
    const ScopedLogVariable variable("1");
    const bib::Logger logger(dataFolder_);

    logger.log("Suche", 12, 345us);

    EXPECT_EQ(readLines(logFile_).size(), 1u);
}

TEST_F(LoggerTest, IsDisabledAtStartWithoutEnvironmentVariable) {
    const ScopedLogVariable variable(std::nullopt);
    const bib::Logger logger(dataFolder_);

    logger.log("Suche", 12, 345us);

    EXPECT_FALSE(fs::exists(logFile_));
}

TEST_F(LoggerTest, IsDisabledAtStartByAnyOtherValue) {
    for (const std::string value : {"", "0", "11", "true"}) {
        const ScopedLogVariable variable(value);
        const bib::Logger logger(dataFolder_);

        logger.log("Suche", 12, 345us);

        EXPECT_FALSE(fs::exists(logFile_)) << "BIB_LOG=" << value;
    }
}
