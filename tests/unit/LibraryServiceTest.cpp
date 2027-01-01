#include <chrono>
#include <cstdint>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "MemoryStorage.hpp"
#include "TestTime.hpp"
#include "bib/Book.hpp"
#include "bib/BookInput.hpp"
#include "bib/BookStatus.hpp"
#include "bib/ErrorCode.hpp"
#include "bib/LibraryData.hpp"
#include "bib/LibraryService.hpp"
#include "bib/Member.hpp"
#include "bib/MemberInput.hpp"

namespace {
    std::chrono::sys_seconds fixedClock() {
        return bib::test::localTime(2026, 12, 29, 12, 0, 0);
    }

    // Zählt mit, wie oft gespeichert wurde.
    class CountingStorage : public bib::MemoryStorage {
    public:
        using MemoryStorage::MemoryStorage;

        bib::Result<std::chrono::sys_seconds> saveBooks(const std::vector<bib::Book>& books,
                                                        std::uint32_t nextId) override {
            ++bookSaves;
            return MemoryStorage::saveBooks(books, nextId);
        }

        bib::Result<std::chrono::sys_seconds> saveMembers(const std::vector<bib::Member>& members,
                                                          std::uint32_t nextId) override {
            ++memberSaves;
            return MemoryStorage::saveMembers(members, nextId);
        }

        int bookSaves = 0;
        int memberSaves = 0;
    };

    bib::BookInput momoInput() {
        return {.isbn = "978-3-16-148410-0", .title = " Momo ", .author = "Michael Ende", .year = "1973"};
    }

    bib::MemberInput erikaInput() {
        return {.firstName = " Erika ", .lastName = "Mustermann", .email = "erika@example.org"};
    }

    constexpr std::uint32_t unknownId = 9999;

    class LibraryServiceTest : public testing::Test {
    protected:
        // Der zuletzt gespeicherte Bestand.
        bib::LibraryData saved() { return *storage_.loadAll().value(); }

        // Startet mit einem verfügbaren Buch 1 und Buch 2, ausgeliehen an Person 42.
        void loadBooks() {
            bib::Book lent(2, "9783161484100", "Der Process", "Franz Kafka", 1925);
            lent.lendTo(42);
            storage_.saveBooks({bib::Book(1, "9783161484100", "Krabat", "Otfried Preußler", 1971), lent}, 3);
            ASSERT_TRUE(service_.load().ok());
            storage_.bookSaves = 0;
        }

        // Startet mit Person 1 ohne Ausleihen und Person 42, die so viele Bücher ausgeliehen hat.
        void loadMembers(std::uint32_t lentBooks) {
            storage_.saveMembers({bib::Member(1, "Jonas", "Weber", "jonas@example.org"),
                                  bib::Member(42, "Lena", "Hoffmann", "lena@example.org")},
                                 43);
            std::vector<bib::Book> books;
            for (std::uint32_t id = 1; id <= lentBooks; ++id) {
                books.emplace_back(id, "9783161484100", "Momo", "Michael Ende", 1973);
                books.back().lendTo(42);
            }
            storage_.saveBooks(books, lentBooks + 1);
            ASSERT_TRUE(service_.load().ok());
            storage_.memberSaves = 0;
        }

        CountingStorage storage_{fixedClock};
        bib::LibraryService service_{storage_, fixedClock};
    };
}

TEST_F(LibraryServiceTest, AddsCleanedBookAndSavesItImmediately) {
    const auto result = service_.addBook(momoInput());

    ASSERT_EQ(result.code(), bib::ErrorCode::Ok);
    EXPECT_EQ(result.value()->id(), 1u);

    EXPECT_EQ(storage_.bookSaves, 1);
    EXPECT_EQ(storage_.memberSaves, 0);
    EXPECT_EQ(saved().books.nextId, 2u);
    const auto books = saved().books.items;
    ASSERT_EQ(books.size(), 1u);
    EXPECT_EQ(books[0].isbn(), "9783161484100");
    EXPECT_EQ(books[0].title(), "Momo");
    EXPECT_EQ(books[0].author(), "Michael Ende");
    EXPECT_EQ(books[0].year(), 1973);
    EXPECT_EQ(books[0].status(), bib::BookStatus::Available);
}

TEST_F(LibraryServiceTest, RejectsInvalidBookWithoutSaving) {
    bib::BookInput input = momoInput();
    input.title = "";
    input.year = "1449";

    const auto result = service_.addBook(input);

    EXPECT_EQ(result.code(), bib::ErrorCode::InvalidInput);
    ASSERT_EQ(result.fieldErrors().size(), 2u);
    EXPECT_EQ(result.fieldErrors()[0].field, "title");
    EXPECT_EQ(result.fieldErrors()[1].field, "year");
    EXPECT_EQ(storage_.bookSaves, 0);

    // Die abgelehnte Eingabe hat auch keine ID verbraucht.
    EXPECT_EQ(service_.addBook(momoInput()).value()->id(), 1u);
}

TEST_F(LibraryServiceTest, AllowsSeveralCopiesWithSameIsbn) {
    const auto first = service_.addBook(momoInput());
    const auto second = service_.addBook(momoInput());

    ASSERT_TRUE(first.ok());
    ASSERT_TRUE(second.ok());
    EXPECT_NE(first.value()->id(), second.value()->id());
    EXPECT_EQ(saved().books.items.size(), 2u);
}

TEST_F(LibraryServiceTest, ContinuesWithLoadedBooksAndNextId) {
    // Buch 2 wurde vor dem letzten Speichern gelöscht, deshalb ist die nächste ID 3.
    storage_.saveBooks({bib::Book(1, "9783161484100", "Krabat", "Otfried Preußler", 1971)}, 3);
    ASSERT_TRUE(service_.load().ok());

    const auto result = service_.addBook(momoInput());

    ASSERT_TRUE(result.ok());
    EXPECT_EQ(result.value()->id(), 3u);
    const auto books = saved().books.items;
    ASSERT_EQ(books.size(), 2u);
    EXPECT_EQ(books[0].title(), "Krabat");
    EXPECT_EQ(books[1].title(), "Momo");
}

TEST_F(LibraryServiceTest, UpdatesBookAndSavesIt) {
    ASSERT_NO_FATAL_FAILURE(loadBooks());

    const auto result = service_.updateBook(1, momoInput());

    ASSERT_EQ(result.code(), bib::ErrorCode::Ok);
    EXPECT_EQ(result.value()->title(), "Momo");
    EXPECT_EQ(storage_.bookSaves, 1);
    const auto books = saved().books.items;
    ASSERT_EQ(books.size(), 2u);
    EXPECT_EQ(books[0].id(), 1u);
    EXPECT_EQ(books[0].title(), "Momo");
    EXPECT_EQ(books[0].author(), "Michael Ende");
    EXPECT_EQ(books[0].year(), 1973);
    EXPECT_EQ(books[1].title(), "Der Process");
}

TEST_F(LibraryServiceTest, KeepsBorrowerWhenUpdatingLentBook) {
    ASSERT_NO_FATAL_FAILURE(loadBooks());

    ASSERT_TRUE(service_.updateBook(2, momoInput()).ok());

    EXPECT_EQ(saved().books.items[1].title(), "Momo");
    EXPECT_EQ(saved().books.items[1].borrowerId(), 42u);
}

TEST_F(LibraryServiceTest, RejectsInvalidBookUpdate) {
    ASSERT_NO_FATAL_FAILURE(loadBooks());
    bib::BookInput input = momoInput();
    input.title = "";

    EXPECT_EQ(service_.updateBook(1, input).code(), bib::ErrorCode::InvalidInput);

    EXPECT_EQ(storage_.bookSaves, 0);
    EXPECT_EQ(saved().books.items[0].title(), "Krabat");
}

TEST_F(LibraryServiceTest, DeletesAvailableBook) {
    ASSERT_NO_FATAL_FAILURE(loadBooks());

    const auto result = service_.deleteBook(1);

    ASSERT_EQ(result.code(), bib::ErrorCode::Ok);
    EXPECT_EQ(result.value()->title(), "Krabat");
    EXPECT_EQ(storage_.bookSaves, 1);
    const auto books = saved().books.items;
    ASSERT_EQ(books.size(), 1u);
    EXPECT_EQ(books[0].id(), 2u);
}

TEST_F(LibraryServiceTest, DoesNotDeleteLentBook) {
    ASSERT_NO_FATAL_FAILURE(loadBooks());

    const auto result = service_.deleteBook(2);

    EXPECT_EQ(result.code(), bib::ErrorCode::BookNotAvailable);
    EXPECT_EQ(result.message(), "‚Der Process‘ ist ausgeliehen und kann erst nach der Rückgabe gelöscht werden.");
    EXPECT_EQ(storage_.bookSaves, 0);
    EXPECT_EQ(saved().books.items.size(), 2u);
}

TEST_F(LibraryServiceTest, ReportsUnknownBook) {
    const std::string message = "Zur Buch-ID ‚B-09999‘ existiert kein Buch. Bitte die Eingabe prüfen.";

    const auto updated = service_.updateBook(unknownId, momoInput());
    const auto deleted = service_.deleteBook(unknownId);

    EXPECT_EQ(updated.code(), bib::ErrorCode::NotFound);
    EXPECT_EQ(updated.message(), message);
    EXPECT_EQ(deleted.code(), bib::ErrorCode::NotFound);
    EXPECT_EQ(deleted.message(), message);
    EXPECT_EQ(storage_.bookSaves, 0);
}

TEST_F(LibraryServiceTest, AddsCleanedMemberAndSavesIt) {
    const auto result = service_.addMember(erikaInput());

    ASSERT_EQ(result.code(), bib::ErrorCode::Ok);
    EXPECT_EQ(result.value()->id(), 1u);

    EXPECT_EQ(storage_.memberSaves, 1);
    EXPECT_EQ(storage_.bookSaves, 0);
    EXPECT_EQ(saved().members.nextId, 2u);
    const auto members = saved().members.items;
    ASSERT_EQ(members.size(), 1u);
    EXPECT_EQ(members[0].firstName(), "Erika");
    EXPECT_EQ(members[0].lastName(), "Mustermann");
    EXPECT_EQ(members[0].email(), "erika@example.org");
}

TEST_F(LibraryServiceTest, UpdatesMemberAndSavesIt) {
    ASSERT_NO_FATAL_FAILURE(loadMembers(0));

    const auto result = service_.updateMember(1, erikaInput());

    ASSERT_EQ(result.code(), bib::ErrorCode::Ok);
    EXPECT_EQ(result.value()->lastName(), "Mustermann");
    EXPECT_EQ(storage_.memberSaves, 1);
    const auto members = saved().members.items;
    ASSERT_EQ(members.size(), 2u);
    EXPECT_EQ(members[0].id(), 1u);
    EXPECT_EQ(members[0].firstName(), "Erika");
    EXPECT_EQ(members[0].email(), "erika@example.org");
    EXPECT_EQ(members[1].lastName(), "Hoffmann");
}

TEST_F(LibraryServiceTest, RejectsInvalidMemberWithoutSaving) {
    ASSERT_NO_FATAL_FAILURE(loadMembers(0));
    bib::MemberInput input = erikaInput();
    input.email = "erika";

    const auto added = service_.addMember(input);
    const auto updated = service_.updateMember(1, input);

    EXPECT_EQ(added.code(), bib::ErrorCode::InvalidInput);
    ASSERT_EQ(added.fieldErrors().size(), 1u);
    EXPECT_EQ(added.fieldErrors()[0].field, "email");
    EXPECT_EQ(updated.code(), bib::ErrorCode::InvalidInput);
    EXPECT_EQ(storage_.memberSaves, 0);
}

TEST_F(LibraryServiceTest, DeletesMemberWithoutLoans) {
    ASSERT_NO_FATAL_FAILURE(loadMembers(3));

    const auto result = service_.deleteMember(1);

    ASSERT_EQ(result.code(), bib::ErrorCode::Ok);
    EXPECT_EQ(result.value()->lastName(), "Weber");
    EXPECT_EQ(storage_.memberSaves, 1);
    const auto members = saved().members.items;
    ASSERT_EQ(members.size(), 1u);
    EXPECT_EQ(members[0].id(), 42u);
}

TEST_F(LibraryServiceTest, DoesNotDeleteMemberWithSeveralLoans) {
    ASSERT_NO_FATAL_FAILURE(loadMembers(3));

    const auto result = service_.deleteMember(42);

    EXPECT_EQ(result.code(), bib::ErrorCode::HasOpenLoans);
    EXPECT_EQ(result.message(),
              "Lena Hoffmann (A-0042) hat noch 3 ausgeliehene Bücher. Bitte zuerst die Rückgabe buchen.");
    EXPECT_EQ(storage_.memberSaves, 0);
    EXPECT_EQ(saved().members.items.size(), 2u);
}

TEST_F(LibraryServiceTest, DoesNotDeleteMemberWithOneLoan) {
    ASSERT_NO_FATAL_FAILURE(loadMembers(1));

    const auto result = service_.deleteMember(42);

    EXPECT_EQ(result.code(), bib::ErrorCode::HasOpenLoans);
    EXPECT_EQ(result.message(),
              "Lena Hoffmann (A-0042) hat noch 1 ausgeliehenes Buch. Bitte zuerst die Rückgabe buchen.");
}

TEST_F(LibraryServiceTest, ReportsUnknownMember) {
    const std::string message =
        "Zur Ausweis-Nr. ‚A-9999‘ existiert keine ausleihende Person. Bitte die Eingabe prüfen.";

    const auto updated = service_.updateMember(unknownId, erikaInput());
    const auto deleted = service_.deleteMember(unknownId);

    EXPECT_EQ(updated.code(), bib::ErrorCode::NotFound);
    EXPECT_EQ(updated.message(), message);
    EXPECT_EQ(deleted.code(), bib::ErrorCode::NotFound);
    EXPECT_EQ(deleted.message(), message);
    EXPECT_EQ(storage_.memberSaves, 0);
}
