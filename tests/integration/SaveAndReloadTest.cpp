#include <cstddef>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "LibraryFilesTest.hpp"
#include "bib/Book.hpp"
#include "bib/DailyReport.hpp"
#include "bib/Member.hpp"
#include "bib/Transaction.hpp"

namespace {
    using bib::test::ProgramRun;

    void expectSameBooks(const std::vector<bib::Book>& actual, const std::vector<bib::Book>& expected) {
        ASSERT_EQ(actual.size(), expected.size());
        for (std::size_t i = 0; i < expected.size(); ++i) {
            SCOPED_TRACE(expected[i].title());
            EXPECT_EQ(actual[i].id(), expected[i].id());
            EXPECT_EQ(actual[i].isbn(), expected[i].isbn());
            EXPECT_EQ(actual[i].title(), expected[i].title());
            EXPECT_EQ(actual[i].author(), expected[i].author());
            EXPECT_EQ(actual[i].year(), expected[i].year());
            EXPECT_EQ(actual[i].borrowerId(), expected[i].borrowerId());
        }
    }

    void expectSameMembers(const std::vector<bib::Member>& actual, const std::vector<bib::Member>& expected) {
        ASSERT_EQ(actual.size(), expected.size());
        for (std::size_t i = 0; i < expected.size(); ++i) {
            SCOPED_TRACE(expected[i].lastName());
            EXPECT_EQ(actual[i].id(), expected[i].id());
            EXPECT_EQ(actual[i].firstName(), expected[i].firstName());
            EXPECT_EQ(actual[i].lastName(), expected[i].lastName());
            EXPECT_EQ(actual[i].email(), expected[i].email());
        }
    }

    void expectSameTransactions(const std::vector<bib::Transaction>& actual,
                                const std::vector<bib::Transaction>& expected) {
        ASSERT_EQ(actual.size(), expected.size());
        for (std::size_t i = 0; i < expected.size(); ++i) {
            SCOPED_TRACE(expected[i].id);
            EXPECT_EQ(actual[i].id, expected[i].id);
            EXPECT_EQ(actual[i].type, expected[i].type);
            EXPECT_EQ(actual[i].bookId, expected[i].bookId);
            EXPECT_EQ(actual[i].memberId, expected[i].memberId);
            EXPECT_EQ(actual[i].timestamp, expected[i].timestamp);
            EXPECT_EQ(actual[i].bookTitle, expected[i].bookTitle);
            EXPECT_EQ(actual[i].memberName, expected[i].memberName);
        }
    }

    class SaveAndReloadTest : public bib::test::LibraryFilesTest {};
}

TEST_F(SaveAndReloadTest, I1RestoresAllRecords) {
    ASSERT_NO_FATAL_FAILURE(saveSampleLibrary());
    ProgramRun before(folder_);
    ASSERT_TRUE(before.service.load().ok());
    ASSERT_TRUE(before.service.returnBook(momoId).ok());
    ASSERT_TRUE(before.service.lendBook(erikaId, krabatId).ok());

    ProgramRun after(folder_);
    ASSERT_TRUE(after.service.load().ok());

    const auto books = after.service.searchBooks("", std::nullopt);
    ASSERT_TRUE(books.ok());
    EXPECT_EQ(books.value()->size(), 2u);
    expectSameBooks(*books.value(), *before.service.searchBooks("", std::nullopt).value());

    const auto members = after.service.searchMembers("");
    ASSERT_TRUE(members.ok());
    EXPECT_EQ(members.value()->size(), 1u);
    expectSameMembers(*members.value(), *before.service.searchMembers("").value());

    const auto report = after.service.dailyReport(today);
    ASSERT_TRUE(report.ok());
    EXPECT_EQ(report.value()->transactions().size(), 3u);
    expectSameTransactions(report.value()->transactions(), before.service.dailyReport(today).value()->transactions());
}

TEST_F(SaveAndReloadTest, I1ContinuesWithNextFreeIds) {
    ASSERT_NO_FATAL_FAILURE(saveSampleLibrary());
    {
        // Die höchsten IDs wieder löschen: Sie dürfen auch nach dem Neustart nicht neu vergeben werden.
        ProgramRun run(folder_);
        ASSERT_TRUE(run.service.load().ok());
        ASSERT_TRUE(run.service.deleteBook(krabatId).ok());
        ASSERT_TRUE(run.service.addMember(erika_).ok());
        ASSERT_TRUE(run.service.deleteMember(erikaId + 1).ok());
    }

    ProgramRun run(folder_);
    ASSERT_TRUE(run.service.load().ok());
    const auto book = run.service.addBook(krabat_);
    const auto member = run.service.addMember(erika_);
    const auto transaction = run.service.returnBook(momoId);

    ASSERT_TRUE(book.ok());
    EXPECT_EQ(book.value()->id(), krabatId + 1);
    ASSERT_TRUE(member.ok());
    EXPECT_EQ(member.value()->id(), erikaId + 2);
    ASSERT_TRUE(transaction.ok());
    EXPECT_EQ(transaction.value()->id, 2u);
}

TEST_F(SaveAndReloadTest, I2StartsEmptyWithoutFiles) {
    ProgramRun run(folder_);

    const auto loaded = run.service.load();

    EXPECT_TRUE(loaded.ok()) << loaded.message();
    EXPECT_TRUE(run.service.searchBooks("", std::nullopt).value()->empty());
    EXPECT_TRUE(run.service.searchMembers("").value()->empty());
    EXPECT_TRUE(run.service.dailyReport(today).value()->transactions().empty());
    EXPECT_EQ(*run.service.lastSaved().value(), std::nullopt);
    EXPECT_FALSE(std::filesystem::exists(folder_));
}

TEST_F(SaveAndReloadTest, I9KeepsUmlautsAndSpecialCharacters) {
    const std::string title = "Äpfel, Öl & Übermut: „Größe“ – 50 % <b>€</b> \\ 日本 📚";
    const std::string author = "Zoë O'Brien-Çelik";
    const std::string firstName = "Jürgen";
    const std::string lastName = "Łukasz-Müßig";
    {
        ProgramRun run(folder_);
        ASSERT_TRUE(run.service
                        .addBook({.isbn = "9783161484100", .title = title, .author = author, .year = "2001"})
                        .ok());
        ASSERT_TRUE(run.service
                        .addMember({.firstName = firstName, .lastName = lastName, .email = "juergen@example.org"})
                        .ok());
        ASSERT_TRUE(run.service.lendBook(1, 1).ok());
    }

    ProgramRun run(folder_);
    ASSERT_TRUE(run.service.load().ok());

    const auto book = run.service.findBook(1);
    ASSERT_TRUE(book.ok());
    EXPECT_EQ(book.value()->title(), title);
    EXPECT_EQ(book.value()->author(), author);
    const auto member = run.service.findMember(1);
    ASSERT_TRUE(member.ok());
    EXPECT_EQ(member.value()->firstName(), firstName);
    EXPECT_EQ(member.value()->lastName(), lastName);
    const auto report = run.service.dailyReport(today);
    ASSERT_TRUE(report.ok());
    ASSERT_EQ(report.value()->transactions().size(), 1u);
    EXPECT_EQ(report.value()->transactions()[0].bookTitle, title);
    EXPECT_EQ(report.value()->transactions()[0].memberName, firstName + " " + lastName);
}
