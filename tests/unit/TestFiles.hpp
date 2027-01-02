#ifndef BIBLIOTHEKSVERWALTUNG_TESTFILES_HPP
#define BIBLIOTHEKSVERWALTUNG_TESTFILES_HPP

#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <ios>
#include <iterator>
#include <string>
#include <system_error>
#include <vector>

#include "bib/BinaryWriter.hpp"
#include "bib/Crc32.hpp"

// Gemeinsame Hilfen für Tests, die echte Dateien brauchen.
namespace bib::test {
    using Bytes = std::vector<std::uint8_t>;

    inline Bytes readBytes(const std::filesystem::path& file) {
        std::ifstream in(file, std::ios::binary);
        return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
    }

    // Mit ASSERT_NO_FATAL_FAILURE aufrufen, damit der Test bei einem Fehler abbricht.
    inline void writeBytes(const std::filesystem::path& file, const Bytes& bytes) {
        std::ofstream out(file, std::ios::binary);
        for (const std::uint8_t byte : bytes) {
            out.put(static_cast<char>(byte));
        }
        out.close();
        ASSERT_TRUE(out);
    }

    // Jede Datendatei endet mit einer CRC-32 über alle Bytes davor.
    inline constexpr std::size_t checksumSize = 4;

    // Ersetzt die Prüfsumme, damit eine andere Prüfung den Fehler finden muss.
    inline Bytes withValidChecksum(Bytes bytes) {
        bytes.resize(bytes.size() - checksumSize);
        BinaryWriter checksum;
        checksum.writeU32(crc32(bytes));
        bytes.insert(bytes.end(), checksum.bytes().begin(), checksum.bytes().end());
        return bytes;
    }

    // Jeder Test bekommt einen eigenen leeren Ordner, der danach wieder verschwindet.
    class TemporaryFolderTest : public testing::Test {
    protected:
        void SetUp() override {
            std::filesystem::remove_all(root_);
            std::filesystem::create_directories(root_);
        }

        // Läuft auch nach einem fehlgeschlagenen Test.
        void TearDown() override {
            std::error_code ignored;
            std::filesystem::remove_all(root_, ignored);
        }

        const std::filesystem::path root_ = std::filesystem::path(testing::TempDir()) / uniqueName();

    private:
        static std::string uniqueName() {
            const auto* info = testing::UnitTest::GetInstance()->current_test_info();
            return std::string("bib_") + info->test_suite_name() + "_" + info->name();
        }
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_TESTFILES_HPP
