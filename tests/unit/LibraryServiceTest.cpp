#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#include <gtest/gtest.h>

#include "FailingStorage.hpp"
#include "MemoryStorage.hpp"
#include "TestFiles.hpp"
#include "TestTime.hpp"
#include "bib/Book.hpp"
#include "bib/BookInput.hpp"
#include "bib/BookStatus.hpp"
#include "bib/ErrorCode.hpp"
#include "bib/LibraryData.hpp"
#include "bib/LibraryService.hpp"
#include "bib/Logger.hpp"
#include "bib/Member.hpp"
#include "bib/MemberInput.hpp"
#include "bib/Messages.hpp"
#include "bib/Transaction.hpp"
#include "bib/TransactionType.hpp"

namespace {
    std::chrono::sys_seconds fixedClock() {
        return bib::test::localTime(2026, 12, 29, 12, 0, 0);
    }

    enum class Fault { None, Error, Exception };

    // Zählt mit, wie oft gespeichert wurde, und lässt das Speichern auf Wunsch je Datei scheitern.
    class ControlledStorage : public bib::MemoryStorage {
    public:
        using MemoryStorage::MemoryStorage;

        bib::Result<std::chrono::sys_seconds> saveBooks(const std::vector<bib::Book>& books,
                                                        std::uint32_t nextId) override {
            ++bookSaves;
            const Fault fault = bookSaves == 1 ? firstBookFault : laterBookFault;
            return fault == Fault::None ? MemoryStorage::saveBooks(books, nextId) : fail(fault, "buecher.dat");
        }

        bib::Result<std::chrono::sys_seconds> saveMembers(const std::vector<bib::Member>& members,
                                                          std::uint32_t nextId) override {
            ++memberSaves;
            return memberFault == Fault::None ? MemoryStorage::saveMembers(members, nextId)
                                              : fail(memberFault, "ausleihende.dat");
        }

        bib::Result<std::chrono::sys_seconds> saveTransactions(const std::vector<bib::Transaction>& transactions,
                                                               std::uint32_t nextId) override {
            ++transactionSaves;
            return transactionFault == Fault::None ? MemoryStorage::saveTransactions(transactions, nextId)
                                                   : fail(transactionFault, "vorgaenge.dat");
        }

        int bookSaves = 0;
        int memberSaves = 0;
        int transactionSaves = 0;

        // Getrennt, weil eine Rücknahme buecher.dat ein zweites Mal schreibt.
        Fault firstBookFault = Fault::None;
        Fault laterBookFault = Fault::None;
        Fault memberFault = Fault::None;
        Fault transactionFault = Fault::None;

    private:
        static bib::Result<std::chrono::sys_seconds> fail(Fault fault, std::string_view fileName) {
            if (fault == Fault::Exception) {
                throw std::runtime_error("unerwartet");
            }
            return bib::Result<std::chrono::sys_seconds>::failure(bib::ErrorCode::StorageError,
                                                                  bib::storageErrorMessage(fileName));
        }
    };

    template <typename T>
    void expectInternalError(const bib::Result<T>& result) {
        EXPECT_EQ(result.code(), bib::ErrorCode::InternalError);
        EXPECT_EQ(result.message(), "Ein unerwarteter Fehler ist aufgetreten. Ihre Daten wurden nicht verändert.");
    }

    // Speicher mit einer beschädigten Buchdatei.
    class CorruptStorage : public bib::MemoryStorage {
    public:
        using MemoryStorage::MemoryStorage;

        bib::Result<bib::LibraryData> loadAll() override {
            return bib::Result<bib::LibraryData>::failure(bib::ErrorCode::CorruptFile,
                                                          bib::corruptFileMessage("buecher.dat"));
        }
    };

    std::chrono::sys_seconds processLendTime() {
        return bib::test::localTime(2026, 12, 7, 10, 30, 0);
    }

    template <typename T>
    std::vector<std::uint32_t> idsOf(const std::vector<T>& records) {
        std::vector<std::uint32_t> ids;
        for (const T& record : records) {
            ids.push_back(record.id());
        }
        return ids;
    }

    using Ids = std::vector<std::uint32_t>;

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

        // Startet mit Jonas (1) und Lena (42). Lena hat seit dem 07.12.2026 „Der Process“ (1042),
        // „Krabat“ (1) ist verfügbar.
        void loadLoans() {
            storage_.saveMembers({bib::Member(1, "Jonas", "Weber", "jonas@example.org"),
                                  bib::Member(42, "Lena", "Hoffmann", "lena@example.org")},
                                 43);
            bib::Book process(1042, "9783161484100", "Der Process", "Franz Kafka", 1925);
            process.lendTo(42);
            storage_.saveBooks({bib::Book(1, "9783161484100", "Krabat", "Otfried Preußler", 1971), process}, 1043);
            storage_.saveTransactions({{.id = 1,
                                        .type = bib::TransactionType::Lend,
                                        .bookId = 1042,
                                        .memberId = 42,
                                        .timestamp = processLendTime(),
                                        .bookTitle = "Der Process",
                                        .memberName = "Lena Hoffmann"}},
                                      2);
            ASSERT_TRUE(service_.load().ok());
            storage_.bookSaves = 0;
            storage_.memberSaves = 0;
            storage_.transactionSaves = 0;
        }

        // Nach einer abgelehnten Buchung: nichts gespeichert und auch im Arbeitsspeicher nichts geändert.
        void expectLoansUnchanged() {
            EXPECT_EQ(storage_.bookSaves, 0);
            EXPECT_EQ(storage_.memberSaves, 0);
            EXPECT_EQ(storage_.transactionSaves, 0);
            expectLoansAsLoaded();
        }

        // Arbeitsspeicher und gespeicherter Bestand sind wie nach loadLoans().
        void expectLoansAsLoaded() {
            EXPECT_EQ(saved().books.items[0].borrowerId(), bib::noId);
            EXPECT_EQ(saved().books.items[1].borrowerId(), 42u);
            EXPECT_EQ(saved().transactions.items.size(), 1u);
            EXPECT_EQ(saved().transactions.nextId, 2u);
            EXPECT_EQ(service_.findBook(1).value()->borrowerId(), bib::noId);
            EXPECT_EQ(service_.findBook(1042).value()->borrowerId(), 42u);
            EXPECT_TRUE(service_.dailyReport(today_).value()->transactions().empty());
        }

        const std::chrono::year_month_day today_{std::chrono::year{2026}, std::chrono::month{12}, std::chrono::day{29}};
        ControlledStorage storage_{fixedClock};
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

TEST_F(LibraryServiceTest, LendsAvailableBook) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());

    const auto result = service_.lendBook(42, 1);

    ASSERT_EQ(result.code(), bib::ErrorCode::Ok);
    EXPECT_EQ(result.value()->id, 2u);
    EXPECT_EQ(saved().books.items[0].status(), bib::BookStatus::Lent);
    EXPECT_EQ(saved().books.items[0].borrowerId(), 42u);

    EXPECT_EQ(saved().transactions.nextId, 3u);
    const auto transactions = saved().transactions.items;
    ASSERT_EQ(transactions.size(), 2u);
    EXPECT_EQ(transactions[1].id, 2u);
    EXPECT_EQ(transactions[1].type, bib::TransactionType::Lend);
    EXPECT_EQ(transactions[1].bookId, 1u);
    EXPECT_EQ(transactions[1].memberId, 42u);
    EXPECT_EQ(transactions[1].timestamp, fixedClock());
    EXPECT_EQ(transactions[1].bookTitle, "Krabat");
    EXPECT_EQ(transactions[1].memberName, "Lena Hoffmann");

    EXPECT_EQ(storage_.bookSaves, 1);
    EXPECT_EQ(storage_.transactionSaves, 1);
    EXPECT_EQ(storage_.memberSaves, 0);
}

TEST_F(LibraryServiceTest, DoesNotLendLentBook) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());

    // Jonas fragt an, die Meldung muss aber Lena nennen.
    const auto result = service_.lendBook(1, 1042);

    EXPECT_EQ(result.code(), bib::ErrorCode::BookNotAvailable);
    EXPECT_EQ(result.message(),
              "‚Der Process‘ (B-01042) ist bereits ausgeliehen: an Lena Hoffmann (A-0042) seit 07.12.2026.");
    expectLoansUnchanged();
}

TEST_F(LibraryServiceTest, ReportsUnknownBookWhenLending) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());

    const auto result = service_.lendBook(42, unknownId);

    EXPECT_EQ(result.code(), bib::ErrorCode::NotFound);
    EXPECT_EQ(result.message(), "Zur Buch-ID ‚B-09999‘ existiert kein Buch. Bitte die Eingabe prüfen.");
    expectLoansUnchanged();
}

TEST_F(LibraryServiceTest, ReportsUnknownMemberWhenLending) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());

    const auto result = service_.lendBook(17, 1);

    EXPECT_EQ(result.code(), bib::ErrorCode::NotFound);
    EXPECT_EQ(result.message(),
              "Zur Ausweis-Nr. ‚A-0017‘ existiert keine ausleihende Person. Bitte die Eingabe prüfen.");
    expectLoansUnchanged();
}

TEST_F(LibraryServiceTest, ReportsInternalErrorWhenLendTransactionIsMissing) {
    // Möglich nach einem Absturz zwischen den beiden Dateien (OE-3.1).
    ASSERT_NO_FATAL_FAILURE(loadLoans());
    storage_.saveTransactions({}, 1);
    ASSERT_TRUE(service_.load().ok());

    const auto result = service_.lendBook(1, 1042);

    EXPECT_EQ(result.code(), bib::ErrorCode::InternalError);
    EXPECT_EQ(result.message(), "Ein unerwarteter Fehler ist aufgetreten. Ihre Daten wurden nicht verändert.");
    EXPECT_TRUE(service_.returnBook(1042).ok());
}

TEST_F(LibraryServiceTest, ReturnsLentBook) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());

    const auto result = service_.returnBook(1042);

    ASSERT_EQ(result.code(), bib::ErrorCode::Ok);
    EXPECT_EQ(result.value()->id, 2u);
    EXPECT_EQ(saved().books.items[1].status(), bib::BookStatus::Available);
    EXPECT_EQ(saved().books.items[1].borrowerId(), bib::noId);

    const auto transactions = saved().transactions.items;
    ASSERT_EQ(transactions.size(), 2u);
    EXPECT_EQ(transactions[0].type, bib::TransactionType::Lend);
    EXPECT_EQ(transactions[1].type, bib::TransactionType::Return);
    EXPECT_EQ(transactions[1].bookId, 1042u);
    EXPECT_EQ(transactions[1].memberId, 42u);
    EXPECT_EQ(transactions[1].timestamp, fixedClock());
    EXPECT_EQ(transactions[1].bookTitle, "Der Process");
    EXPECT_EQ(transactions[1].memberName, "Lena Hoffmann");

    EXPECT_EQ(storage_.bookSaves, 1);
    EXPECT_EQ(storage_.transactionSaves, 1);
    EXPECT_EQ(storage_.memberSaves, 0);
}

TEST_F(LibraryServiceTest, DoesNotReturnAvailableBook) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());

    const auto result = service_.returnBook(1);

    EXPECT_EQ(result.code(), bib::ErrorCode::BookNotLent);
    EXPECT_EQ(result.message(), "‚Krabat‘ ist nicht ausgeliehen und kann nicht zurückgegeben werden.");
    expectLoansUnchanged();
}

TEST_F(LibraryServiceTest, ReportsUnknownBookWhenReturning) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());

    const auto result = service_.returnBook(unknownId);

    EXPECT_EQ(result.code(), bib::ErrorCode::NotFound);
    EXPECT_EQ(result.message(), "Zur Buch-ID ‚B-09999‘ existiert kein Buch. Bitte die Eingabe prüfen.");
    expectLoansUnchanged();
}

TEST_F(LibraryServiceTest, KeepsTransactionsOfDeletedMember) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());
    ASSERT_TRUE(service_.returnBook(1042).ok());

    ASSERT_TRUE(service_.deleteMember(42).ok());

    EXPECT_EQ(saved().transactions.items.size(), 2u);
    const auto report = service_.dailyReport(today_);
    ASSERT_TRUE(report.ok());
    ASSERT_EQ(report.value()->transactions().size(), 1u);
    EXPECT_EQ(report.value()->transactions()[0].memberName, "Lena Hoffmann");
}

TEST_F(LibraryServiceTest, SearchesBooksByTextAndStatus) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());

    EXPECT_EQ(idsOf(*service_.searchBooks(" kafka ", std::nullopt).value()), Ids{1042});
    EXPECT_EQ(idsOf(*service_.searchBooks("", std::nullopt).value()), (Ids{1, 1042}));
    EXPECT_EQ(idsOf(*service_.searchBooks("", bib::BookStatus::Available).value()), Ids{1});
    EXPECT_EQ(idsOf(*service_.searchBooks("kafka", bib::BookStatus::Available).value()), Ids{});
}

TEST_F(LibraryServiceTest, SearchesMembers) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());

    EXPECT_EQ(idsOf(*service_.searchMembers("lena hoffmann").value()), Ids{42});
    EXPECT_EQ(idsOf(*service_.searchMembers("").value()), (Ids{1, 42}));
}

TEST_F(LibraryServiceTest, RejectsTooLongSearchTerm) {
    const std::string allowed(100, 'a');
    const std::string tooLong(101, 'a');

    EXPECT_TRUE(service_.searchBooks(allowed, std::nullopt).ok());
    EXPECT_TRUE(service_.searchMembers(allowed).ok());
    EXPECT_EQ(service_.searchBooks(tooLong, std::nullopt).code(), bib::ErrorCode::InvalidInput);
    EXPECT_EQ(service_.searchMembers(tooLong).code(), bib::ErrorCode::InvalidInput);
}

TEST_F(LibraryServiceTest, ListsLoansOfMemberWithLendDates) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());
    ASSERT_TRUE(service_.lendBook(42, 1).ok());

    const auto loans = service_.loansOfMember(42);

    ASSERT_TRUE(loans.ok());
    EXPECT_EQ(idsOf(*loans.value()), (Ids{1, 1042}));
    EXPECT_EQ(*service_.lendDate(1).value(), fixedClock());
    EXPECT_EQ(*service_.lendDate(1042).value(), processLendTime());
    EXPECT_TRUE(service_.loansOfMember(1).value()->empty());
}

TEST_F(LibraryServiceTest, HasNoLendDateForReturnedBook) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());
    ASSERT_TRUE(service_.returnBook(1042).ok());

    const auto result = service_.lendDate(1042);

    ASSERT_TRUE(result.ok());
    EXPECT_EQ(*result.value(), std::nullopt);
}

TEST_F(LibraryServiceTest, ReportsUnknownIdsInQueries) {
    EXPECT_EQ(service_.loansOfMember(unknownId).code(), bib::ErrorCode::NotFound);
    EXPECT_EQ(service_.lendDate(unknownId).code(), bib::ErrorCode::NotFound);
}

TEST_F(LibraryServiceTest, ReportsTransactionsOfDay) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());
    ASSERT_TRUE(service_.lendBook(1, 1).ok());

    const auto report = service_.dailyReport(today_);

    ASSERT_TRUE(report.ok());
    EXPECT_EQ(report.value()->lendCount(), 1u);
    EXPECT_EQ(report.value()->returnCount(), 0u);
    ASSERT_EQ(report.value()->transactions().size(), 1u);
    EXPECT_EQ(report.value()->transactions()[0].bookTitle, "Krabat");
}

TEST_F(LibraryServiceTest, RejectsInvalidReportDate) {
    using namespace std::chrono_literals;

    EXPECT_EQ(service_.dailyReport(2026y / 2 / 30).code(), bib::ErrorCode::InvalidInput);
}

TEST_F(LibraryServiceTest, RemembersTimeOfLastSave) {
    EXPECT_EQ(*service_.lastSaved().value(), std::nullopt);

    ASSERT_TRUE(service_.addMember(erikaInput()).ok());

    EXPECT_EQ(*service_.lastSaved().value(), fixedClock());
}

TEST(LibraryServiceRestartTest, TakesLastSaveTimeFromLoadedStorage) {
    auto now = processLendTime();
    const auto clock = [&now] { return now; };
    bib::MemoryStorage storage(clock);
    storage.saveBooks({}, 1);
    now = fixedClock();
    bib::LibraryService service(storage, clock);

    ASSERT_TRUE(service.load().ok());
    EXPECT_EQ(*service.lastSaved().value(), processLendTime());

    ASSERT_TRUE(service.addBook(momoInput()).ok());
    EXPECT_EQ(*service.lastSaved().value(), fixedClock());
}

TEST(LibraryServiceLoadTest, ReportsCorruptFile) {
    CorruptStorage storage(fixedClock);
    bib::LibraryService service(storage, fixedClock);

    const auto result = service.load();

    EXPECT_EQ(result.code(), bib::ErrorCode::CorruptFile);
    EXPECT_EQ(result.message(), bib::corruptFileMessage("buecher.dat"));
}

TEST_F(LibraryServiceTest, FindsSingleRecords) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());

    const auto book = service_.findBook(1042);
    const auto member = service_.findMember(42);

    ASSERT_TRUE(book.ok());
    EXPECT_EQ(book.value()->title(), "Der Process");
    ASSERT_TRUE(member.ok());
    EXPECT_EQ(member.value()->lastName(), "Hoffmann");
    EXPECT_EQ(service_.findBook(unknownId).code(), bib::ErrorCode::NotFound);
    EXPECT_EQ(service_.findMember(unknownId).code(), bib::ErrorCode::NotFound);
}

TEST_F(LibraryServiceTest, ValidatesInputWithoutChangingAnything) {
    bib::BookInput book = momoInput();
    book.title = "";
    book.year = "1449";
    bib::MemberInput member = erikaInput();
    member.email = "erika";

    EXPECT_TRUE(service_.validateBook(momoInput()).ok());
    EXPECT_TRUE(service_.validateMember(erikaInput()).ok());
    const auto invalidBook = service_.validateBook(book);
    const auto invalidMember = service_.validateMember(member);

    EXPECT_EQ(invalidBook.code(), bib::ErrorCode::InvalidInput);
    EXPECT_EQ(invalidBook.fieldErrors().size(), 2u);
    EXPECT_EQ(invalidMember.code(), bib::ErrorCode::InvalidInput);
    EXPECT_EQ(invalidMember.fieldErrors().size(), 1u);
    EXPECT_EQ(storage_.bookSaves, 0);
    EXPECT_EQ(storage_.memberSaves, 0);
    EXPECT_TRUE(service_.searchBooks("", std::nullopt).value()->empty());
    EXPECT_TRUE(service_.searchMembers("").value()->empty());
}

namespace {
    class LibraryServiceLoggingTest : public bib::test::TemporaryFolderTest {
    protected:
        // Alle Einträge ohne die Laufzeit, denn die ist jedes Mal anders.
        std::vector<std::string> entries() const {
            std::ifstream in(logFile_);
            std::vector<std::string> result;
            for (std::string line; std::getline(in, line);) {
                result.push_back(line.substr(0, line.find(',')));
            }
            return result;
        }

        void runLoggedOperations() {
            ASSERT_TRUE(service_.addBook(momoInput()).ok());
            ASSERT_TRUE(service_.addMember(erikaInput()).ok());
            ASSERT_TRUE(service_.lendBook(1, 1).ok());
            ASSERT_TRUE(service_.load().ok());
            ASSERT_TRUE(service_.searchBooks("momo", std::nullopt).ok());
            ASSERT_TRUE(service_.searchMembers("niemand").ok());
            ASSERT_TRUE(service_.dailyReport({std::chrono::year{2026}, std::chrono::month{12}, std::chrono::day{29}}).ok());
        }

        const std::filesystem::path logFile_ = root_ / "protokoll.log";
        bib::Logger logger_{root_ / "daten"};
        bib::MemoryStorage storage_{fixedClock};
        bib::LibraryService service_{storage_, fixedClock, &logger_};
    };
}

TEST_F(LibraryServiceLoggingTest, LogsSavingLoadingSearchAndReport) {
    logger_.setEnabled(true);

    ASSERT_NO_FATAL_FAILURE(runLoggedOperations());

    EXPECT_EQ(entries(), (std::vector<std::string>{
        "Speichern Bücher: 1 Treffer",
        "Speichern Personen: 1 Treffer",
        "Speichern Bücher: 1 Treffer",
        "Speichern Vorgänge: 1 Treffer",
        "Laden: 3 Treffer",
        "Suche Bücher: 1 Treffer",
        "Suche Personen: 0 Treffer",
        "Tagesbericht: 1 Treffer",
    }));
}

TEST_F(LibraryServiceLoggingTest, WritesNothingWhenLoggerIsDisabled) {
    logger_.setEnabled(false);

    ASSERT_NO_FATAL_FAILURE(runLoggedOperations());

    EXPECT_FALSE(std::filesystem::exists(logFile_));
}

TEST(LibraryServiceFailingStorageTest, TakesBackAddedRecordsWhenNothingCanBeSaved) {
    bib::FailingStorage storage;
    bib::LibraryService service(storage, fixedClock);

    const auto book = service.addBook(momoInput());
    const auto member = service.addMember(erikaInput());

    EXPECT_EQ(book.code(), bib::ErrorCode::StorageError);
    EXPECT_EQ(book.message(), bib::storageErrorMessage("buecher.dat"));
    EXPECT_EQ(member.code(), bib::ErrorCode::StorageError);
    EXPECT_EQ(member.message(), bib::storageErrorMessage("ausleihende.dat"));
    EXPECT_TRUE(service.searchBooks("", std::nullopt).value()->empty());
    EXPECT_TRUE(service.searchMembers("").value()->empty());
}

// Jeder Test läuft einmal mit StorageError und einmal mit einer Ausnahme beim Speichern.
namespace {
    class LibraryServiceRollbackTest : public LibraryServiceTest, public testing::WithParamInterface<Fault> {
    protected:
        template <typename T>
        static void expectFailure(const bib::Result<T>& result, std::string_view fileName) {
            if (GetParam() == Fault::Exception) {
                expectInternalError(result);
            } else {
                EXPECT_EQ(result.code(), bib::ErrorCode::StorageError);
                EXPECT_EQ(result.message(), bib::storageErrorMessage(fileName));
            }
        }
    };
}

INSTANTIATE_TEST_SUITE_P(Faults, LibraryServiceRollbackTest, testing::Values(Fault::Error, Fault::Exception),
                         [](const testing::TestParamInfo<Fault>& info) {
                             return info.param == Fault::Error ? "StorageError" : "Exception";
                         });

TEST_P(LibraryServiceRollbackTest, TakesBackAddedBookAndItsId) {
    storage_.firstBookFault = GetParam();

    expectFailure(service_.addBook(momoInput()), "buecher.dat");

    EXPECT_TRUE(service_.searchBooks("", std::nullopt).value()->empty());
    EXPECT_EQ(service_.addBook(momoInput()).value()->id(), 1u);
}

TEST_P(LibraryServiceRollbackTest, TakesBackUpdatedBook) {
    ASSERT_NO_FATAL_FAILURE(loadBooks());
    storage_.firstBookFault = GetParam();

    expectFailure(service_.updateBook(2, momoInput()), "buecher.dat");

    EXPECT_EQ(service_.findBook(2).value()->title(), "Der Process");
    EXPECT_EQ(service_.findBook(2).value()->borrowerId(), 42u);
}

TEST_P(LibraryServiceRollbackTest, TakesBackDeletedBook) {
    ASSERT_NO_FATAL_FAILURE(loadBooks());
    storage_.firstBookFault = GetParam();

    expectFailure(service_.deleteBook(1), "buecher.dat");

    // Buch 1 steht wieder vorne, die Liste ist weiter sortiert.
    EXPECT_EQ(idsOf(*service_.searchBooks("", std::nullopt).value()), (Ids{1, 2}));
    EXPECT_EQ(service_.addBook(momoInput()).value()->id(), 3u);
}

TEST_P(LibraryServiceRollbackTest, TakesBackMemberChanges) {
    ASSERT_NO_FATAL_FAILURE(loadMembers(0));
    storage_.memberFault = GetParam();

    expectFailure(service_.addMember(erikaInput()), "ausleihende.dat");
    expectFailure(service_.updateMember(1, erikaInput()), "ausleihende.dat");
    expectFailure(service_.deleteMember(1), "ausleihende.dat");

    EXPECT_EQ(idsOf(*service_.searchMembers("").value()), (Ids{1, 42}));
    EXPECT_EQ(service_.findMember(1).value()->lastName(), "Weber");
    storage_.memberFault = Fault::None;
    EXPECT_EQ(service_.addMember(erikaInput()).value()->id(), 43u);
}

TEST_P(LibraryServiceRollbackTest, TakesBackLoanWhenFirstFileFails) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());
    storage_.firstBookFault = GetParam();

    expectFailure(service_.lendBook(42, 1), "buecher.dat");

    expectLoansAsLoaded();
    EXPECT_EQ(storage_.transactionSaves, 0);
}

TEST_P(LibraryServiceRollbackTest, TakesBackLoanWhenSecondFileFails) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());
    storage_.transactionFault = GetParam();

    expectFailure(service_.lendBook(42, 1), "vorgaenge.dat");

    // buecher.dat wurde ein zweites Mal geschrieben, mit dem alten Stand.
    EXPECT_EQ(storage_.bookSaves, 2);
    expectLoansAsLoaded();

    storage_.transactionFault = Fault::None;
    const auto retry = service_.lendBook(42, 1);
    ASSERT_TRUE(retry.ok());
    EXPECT_EQ(retry.value()->id, 2u);
}

TEST_P(LibraryServiceRollbackTest, TakesBackReturnWhenSecondFileFails) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());
    storage_.transactionFault = GetParam();

    expectFailure(service_.returnBook(1042), "vorgaenge.dat");

    expectLoansAsLoaded();
}

TEST_P(LibraryServiceRollbackTest, SurvivesFailureWhileRestoringFirstFile) {
    ASSERT_NO_FATAL_FAILURE(loadLoans());
    storage_.transactionFault = Fault::Error;
    storage_.laterBookFault = GetParam();

    const auto result = service_.lendBook(42, 1);

    EXPECT_EQ(result.code(), bib::ErrorCode::StorageError);
    EXPECT_EQ(result.message(), bib::storageErrorMessage("vorgaenge.dat"));
    EXPECT_TRUE(service_.findBook(1).value()->isAvailable());
}

TEST(LibraryServiceRestartTest, KeepsLastSaveTimeWhenLoanFails) {
    auto now = processLendTime();
    const auto clock = [&now] { return now; };
    ControlledStorage storage(clock);
    bib::LibraryService service(storage, clock);
    ASSERT_TRUE(service.addMember(erikaInput()).ok());
    ASSERT_TRUE(service.addBook(momoInput()).ok());
    now = fixedClock();
    storage.transactionFault = Fault::Error;

    ASSERT_FALSE(service.lendBook(1, 1).ok());

    EXPECT_EQ(*service.lastSaved().value(), processLendTime());
}

TEST(LibraryServiceExceptionTest, ConvertsExceptionWhileLoading) {
    class ThrowingStorage : public bib::MemoryStorage {
    public:
        using MemoryStorage::MemoryStorage;
        bib::Result<bib::LibraryData> loadAll() override { throw std::runtime_error("unerwartet"); }
    };
    ThrowingStorage storage(fixedClock);
    bib::LibraryService service(storage, fixedClock);

    expectInternalError(service.load());

    EXPECT_TRUE(service.addBook(momoInput()).ok());
}

TEST(LibraryServiceExceptionTest, ConvertsExceptionOfClock) {
    bib::MemoryStorage storage(fixedClock);
    bool broken = false;
    bib::LibraryService service(storage, [&broken] {
        if (broken) {
            throw std::runtime_error("unerwartet");
        }
        return fixedClock();
    });
    ASSERT_TRUE(service.addBook(momoInput()).ok());
    ASSERT_TRUE(service.addMember(erikaInput()).ok());
    broken = true;

    expectInternalError(service.validateBook(momoInput()));
    expectInternalError(service.addBook(momoInput()));
    expectInternalError(service.lendBook(1, 1));

    EXPECT_TRUE(service.findBook(1).value()->isAvailable());
}
