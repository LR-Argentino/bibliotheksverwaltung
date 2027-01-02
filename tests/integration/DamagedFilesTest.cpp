#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>

#include <gtest/gtest.h>

#include "LibraryFilesTest.hpp"
#include "TestFiles.hpp"
#include "bib/ErrorCode.hpp"
#include "bib/Messages.hpp"

namespace {
    using bib::test::Bytes;
    using bib::test::ProgramRun;
    using bib::test::readBytes;
    using bib::test::withValidChecksum;
    using bib::test::writeBytes;

    // Die Version steht direkt hinter der 4 Byte langen Kennung.
    constexpr std::size_t versionOffset = 4;

    // Jeder Test beschädigt buecher.dat eines gültigen Bestands.
    class DamagedFilesTest : public bib::test::LibraryFilesTest {
    protected:
        void SetUp() override {
            LibraryFilesTest::SetUp();
            ASSERT_NO_FATAL_FAILURE(saveSampleLibrary());
        }

        void expectCorruptBooks(const Bytes& damaged, const std::string& message) {
            ASSERT_NO_FATAL_FAILURE(writeBytes(books_, damaged));
            ProgramRun run(folder_);

            const auto loaded = run.service.load();

            EXPECT_EQ(loaded.code(), bib::ErrorCode::CorruptFile);
            EXPECT_EQ(loaded.message(), message);
            EXPECT_TRUE(run.service.searchBooks("", std::nullopt).value()->empty());
            EXPECT_EQ(readBytes(books_), damaged);
        }

        const std::string corruptMessage_ = bib::corruptFileMessage("buecher.dat");
    };
}

TEST_F(DamagedFilesTest, I3RejectsTruncatedFile) {
    Bytes bytes = readBytes(books_);
    ASSERT_GT(bytes.size(), 3u);
    bytes.resize(bytes.size() - 3);

    expectCorruptBooks(bytes, corruptMessage_);
}

TEST_F(DamagedFilesTest, I4RejectsChangedByteInRecord) {
    constexpr std::string_view title = "Momo";
    Bytes bytes = readBytes(books_);
    const auto letter = std::search(bytes.begin(), bytes.end(), title.begin(), title.end());
    ASSERT_NE(letter, bytes.end());
    *letter = 'N';

    expectCorruptBooks(bytes, corruptMessage_);

    // Gegenprobe: Mit passender Prüfsumme ist die Datei gültig. Nur die Prüfsumme hat den Fehler erkannt.
    ASSERT_NO_FATAL_FAILURE(writeBytes(books_, withValidChecksum(bytes)));
    ProgramRun run(folder_);
    ASSERT_TRUE(run.service.load().ok());
    EXPECT_EQ(run.service.findBook(momoId).value()->title(), "Nomo");
}

TEST_F(DamagedFilesTest, I5RejectsMembersFileAsBooksFile) {
    expectCorruptBooks(readBytes(members_), corruptMessage_);
}

// Ohne Datensätze sind beide Dateien gleich aufgebaut, nur die Kennung unterscheidet sie.
TEST_F(DamagedFilesTest, I5RejectsEmptyMembersFileAsBooksFile) {
    const std::filesystem::path otherFolder = root_ / "ohne_personen";
    ProgramRun other(otherFolder);
    ASSERT_TRUE(other.service.addMember(erika_).ok());
    ASSERT_TRUE(other.service.deleteMember(erikaId).ok());

    expectCorruptBooks(readBytes(otherFolder / "ausleihende.dat"), corruptMessage_);
}

TEST_F(DamagedFilesTest, I6NamesUnknownVersion) {
    Bytes bytes = readBytes(books_);
    ASSERT_GT(bytes.size(), versionOffset);
    bytes[versionOffset] = 2;

    // Mit gültiger Prüfsumme, damit sicher die Versionsprüfung anschlägt.
    expectCorruptBooks(withValidChecksum(bytes), bib::unknownVersionMessage("buecher.dat", 2, 1));
}
