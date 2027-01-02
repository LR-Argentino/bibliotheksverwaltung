#include <filesystem>
#include <optional>
#include <string>
#include <system_error>

#include <gtest/gtest.h>

#include "LibraryFilesTest.hpp"
#include "TestFiles.hpp"
#include "bib/ErrorCode.hpp"
#include "bib/Messages.hpp"

namespace fs = std::filesystem;

namespace {
    using bib::test::Bytes;
    using bib::test::ProgramRun;
    using bib::test::readBytes;
    using bib::test::writeBytes;

    class FailedSaveTest : public bib::test::LibraryFilesTest {
    protected:
        void SetUp() override {
            LibraryFilesTest::SetUp();
            ASSERT_NO_FATAL_FAILURE(saveSampleLibrary());
        }

        void TearDown() override {
            // Windows löscht keine schreibgeschützten Dateien.
            std::error_code ignored;
            for (const fs::path& file : {books_, transactions_}) {
                fs::permissions(file, fs::perms::owner_write, fs::perm_options::add, ignored);
            }
            LibraryFilesTest::TearDown();
        }

        // Bucht eine Ausleihe, während die Datei schreibgeschützt ist. Nichts darf sich ändern.
        void expectLendingFails(const fs::path& readOnlyFile, const std::string& message) {
            ProgramRun run(folder_);
            ASSERT_TRUE(run.service.load().ok());
            const Bytes booksBefore = readBytes(books_);
            const Bytes transactionsBefore = readBytes(transactions_);
            constexpr auto allWrite = fs::perms::owner_write | fs::perms::group_write | fs::perms::others_write;
            fs::permissions(readOnlyFile, allWrite, fs::perm_options::remove);

            const auto lent = run.service.lendBook(erikaId, krabatId);

            EXPECT_EQ(lent.code(), bib::ErrorCode::StorageError);
            EXPECT_EQ(lent.message(), message);
            EXPECT_TRUE(run.service.findBook(krabatId).value()->isAvailable());
            EXPECT_EQ(run.service.dailyReport(today).value()->transactions().size(), 1u);
            EXPECT_EQ(readBytes(books_), booksBefore);
            EXPECT_EQ(readBytes(transactions_), transactionsBefore);
        }
    };
}

TEST_F(FailedSaveTest, I7KeepsOldFileWhenSavingIsInterrupted) {
    const Bytes oldBytes = readBytes(books_);
    {
        ProgramRun run(folder_);
        ASSERT_TRUE(run.service.load().ok());
        ASSERT_TRUE(run.service.deleteBook(krabatId).ok());
    }
    // Zustand nach dem Abbruch (OE-5.2): Die neue Fassung ist geschrieben, hat die alte aber nicht ersetzt.
    const fs::path temporary = folder_ / "buecher.dat.tmp";
    ASSERT_NO_FATAL_FAILURE(writeBytes(temporary, readBytes(books_)));
    ASSERT_NO_FATAL_FAILURE(writeBytes(books_, oldBytes));

    ProgramRun run(folder_);
    const auto loaded = run.service.load();

    ASSERT_TRUE(loaded.ok()) << loaded.message();
    EXPECT_EQ(run.service.searchBooks("", std::nullopt).value()->size(), 2u);
    EXPECT_EQ(readBytes(books_), oldBytes);

    // Der Rest stört auch das nächste Speichern nicht.
    EXPECT_TRUE(run.service.addBook(momo_).ok());
    EXPECT_FALSE(fs::exists(temporary));
}

TEST_F(FailedSaveTest, I8KeepsStockWhenBooksFileIsReadOnly) {
    expectLendingFails(books_, bib::storageErrorMessage("buecher.dat"));
}

// buecher.dat ist hier schon geschrieben und muss zurückgesetzt werden.
TEST_F(FailedSaveTest, I8KeepsStockWhenTransactionsFileIsReadOnly) {
    expectLendingFails(transactions_, bib::storageErrorMessage("vorgaenge.dat"));
}
