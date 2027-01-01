#include <chrono>
#include <cstdint>
#include <string>

#include <gtest/gtest.h>

#include "TestTime.hpp"
#include "bib/Book.hpp"
#include "bib/BookRepository.hpp"
#include "bib/DailyReport.hpp"
#include "bib/ReportService.hpp"
#include "bib/Transaction.hpp"
#include "bib/TransactionRepository.hpp"
#include "bib/TransactionType.hpp"

namespace {
    using bib::test::localTime;
    using namespace std::chrono_literals;

    constexpr std::chrono::year_month_day december29 = 2026y / 12 / 29;

    // Bucht einen Vorgang mit der nächsten freien ID.
    void addTransaction(bib::TransactionRepository& repository, std::chrono::sys_seconds timestamp,
                        bib::TransactionType type, std::uint32_t bookId = 1, const std::string& bookTitle = "Momo") {
        repository.add(bib::Transaction{
            .id = repository.nextId(),
            .type = type,
            .bookId = bookId,
            .memberId = 42,
            .timestamp = timestamp,
            .bookTitle = bookTitle,
            .memberName = "Lena Hoffmann",
        });
    }
}

TEST(ReportServiceTest, CountsLoansAndReturnsOfTheDay) {
    // Arrange: 3 Ausleihen und 2 Rückgaben am 29.12., dazu je ein Vorgang am Tag davor und danach.
    bib::TransactionRepository transactions;
    const auto morning = localTime(2026, 12, 29, 9, 0, 0);
    addTransaction(transactions, localTime(2026, 12, 28, 12, 0, 0), bib::TransactionType::Lend);
    addTransaction(transactions, morning, bib::TransactionType::Lend);
    addTransaction(transactions, morning + 1h, bib::TransactionType::Return);
    addTransaction(transactions, morning + 2h, bib::TransactionType::Lend);
    addTransaction(transactions, morning + 3h, bib::TransactionType::Return);
    addTransaction(transactions, morning + 4h, bib::TransactionType::Lend);
    addTransaction(transactions, localTime(2026, 12, 30, 12, 0, 0), bib::TransactionType::Return);
    const bib::ReportService service(transactions);

    // Act
    const bib::DailyReport report = service.createDailyReport(december29);

    // Assert
    EXPECT_TRUE(report.date() == december29);
    EXPECT_EQ(report.lendCount(), 3u);
    EXPECT_EQ(report.returnCount(), 2u);
    ASSERT_EQ(report.transactions().size(), 5u);
    EXPECT_EQ(report.transactions().front().id, 2u);
    EXPECT_EQ(report.transactions().back().id, 6u);
}

TEST(ReportServiceTest, IsEmptyOnDayWithoutTransactions) {
    const bib::TransactionRepository transactions;
    const bib::ReportService service(transactions);

    const bib::DailyReport report = service.createDailyReport(december29);

    EXPECT_TRUE(report.date() == december29);
    EXPECT_EQ(report.lendCount(), 0u);
    EXPECT_EQ(report.returnCount(), 0u);
    EXPECT_TRUE(report.transactions().empty());
}

TEST(ReportServiceTest, SeesTransactionsAddedAfterItsCreation) {
    // Schlägt fehl, wenn der Service eine Kopie des Repositorys hält.
    bib::TransactionRepository transactions;
    const bib::ReportService service(transactions);

    addTransaction(transactions, localTime(2026, 12, 29, 9, 0, 0), bib::TransactionType::Lend);

    EXPECT_EQ(service.createDailyReport(december29).lendCount(), 1u);
}

TEST(ReportServiceTest, KeepsTitleAndNameAfterBookWasRemoved) {
    // Arrange
    bib::BookRepository books;
    books.add(bib::Book(books.nextId(), "9783161484100", "Krabat", "Otfried Preußler", 1971));
    const bib::Book book = *books.findById(1);
    bib::TransactionRepository transactions;
    const auto morning = localTime(2026, 12, 29, 9, 0, 0);
    addTransaction(transactions, morning, bib::TransactionType::Lend, book.id(), book.title());
    addTransaction(transactions, morning + 1h, bib::TransactionType::Return, book.id(), book.title());
    const bib::ReportService service(transactions);

    // Act
    books.remove(book.id());
    const bib::DailyReport report = service.createDailyReport(december29);

    // Assert
    ASSERT_EQ(report.transactions().size(), 2u);
    for (const bib::Transaction& transaction : report.transactions()) {
        EXPECT_EQ(transaction.bookTitle, "Krabat");
        EXPECT_EQ(transaction.memberName, "Lena Hoffmann");
    }
}
