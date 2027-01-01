#include <chrono>
#include <cstdint>
#include <vector>

#include <gtest/gtest.h>

#include "TestTime.hpp"
#include "bib/Transaction.hpp"
#include "bib/TransactionRepository.hpp"
#include "bib/TransactionType.hpp"

namespace {
    using bib::test::localTime;
    using namespace std::chrono_literals;

    using Ids = std::vector<std::uint32_t>;

    constexpr std::chrono::year_month_day december28 = 2026y / 12 / 28;
    constexpr std::chrono::year_month_day december29 = 2026y / 12 / 29;
    constexpr std::chrono::year_month_day december30 = 2026y / 12 / 30;

    // Bucht einen Vorgang mit der nächsten freien ID.
    void addTransaction(bib::TransactionRepository& repository, std::chrono::sys_seconds timestamp,
                        bib::TransactionType type = bib::TransactionType::Lend, std::uint32_t bookId = 1) {
        repository.add(bib::Transaction{
            .id = repository.nextId(),
            .type = type,
            .bookId = bookId,
            .memberId = 42,
            .timestamp = timestamp,
            .bookTitle = "Momo",
            .memberName = "Lena Hoffmann",
        });
    }

    // Nur die IDs, damit sich ein Ergebnis in einer Zeile vergleichen lässt.
    Ids idsOf(const std::vector<bib::Transaction>& transactions) {
        Ids ids;
        for (const bib::Transaction& transaction : transactions) {
            ids.push_back(transaction.id);
        }
        return ids;
    }
}

TEST(TransactionRepositoryTest, StartsEmptyWithFirstIdOne) {
    const bib::TransactionRepository repository;

    EXPECT_TRUE(repository.transactions().empty());
    EXPECT_EQ(repository.nextId(), 1u);
}

TEST(TransactionRepositoryTest, KeepsTransactionsInOrderAndUnchanged) {
    // Arrange
    bib::TransactionRepository repository;
    const auto first = localTime(2026, 12, 29, 9, 0, 0);

    // Act
    addTransaction(repository, first, bib::TransactionType::Lend, 7);
    addTransaction(repository, first + 1h, bib::TransactionType::Return, 7);
    addTransaction(repository, first + 2h, bib::TransactionType::Lend, 8);

    // Assert
    const auto& transactions = repository.transactions();
    EXPECT_EQ(idsOf(transactions), (Ids{1, 2, 3}));
    EXPECT_EQ(transactions[0].timestamp, first);
    EXPECT_EQ(transactions[1].timestamp, first + 1h);
    EXPECT_EQ(transactions[2].timestamp, first + 2h);
    EXPECT_EQ(transactions[0].type, bib::TransactionType::Lend);
    EXPECT_EQ(transactions[0].bookId, 7u);
    EXPECT_EQ(transactions[0].memberId, 42u);
    EXPECT_EQ(transactions[0].bookTitle, "Momo");
    EXPECT_EQ(transactions[0].memberName, "Lena Hoffmann");
}

TEST(TransactionRepositoryTest, FindsAllTransactionsOfADay) {
    bib::TransactionRepository repository;
    addTransaction(repository, localTime(2026, 12, 28, 12, 0, 0));
    addTransaction(repository, localTime(2026, 12, 29, 9, 0, 0));
    addTransaction(repository, localTime(2026, 12, 29, 9, 0, 0));
    addTransaction(repository, localTime(2026, 12, 29, 17, 0, 0));
    addTransaction(repository, localTime(2026, 12, 30, 12, 0, 0));

    EXPECT_EQ(idsOf(repository.findByDate(december28)), (Ids{1}));
    EXPECT_EQ(idsOf(repository.findByDate(december29)), (Ids{2, 3, 4}));
    EXPECT_EQ(idsOf(repository.findByDate(december30)), (Ids{5}));
}

TEST(TransactionRepositoryTest, SplitsDaysAtLocalMidnight) {
    bib::TransactionRepository repository;
    addTransaction(repository, localTime(2026, 12, 29, 0, 0, 0));
    addTransaction(repository, localTime(2026, 12, 29, 23, 59, 59));
    addTransaction(repository, localTime(2026, 12, 30, 0, 0, 0));

    EXPECT_EQ(idsOf(repository.findByDate(december29)), (Ids{1, 2}));
    EXPECT_EQ(idsOf(repository.findByDate(december30)), (Ids{3}));
}

TEST(TransactionRepositoryTest, FindsNothingOnDayWithoutTransactions) {
    bib::TransactionRepository repository;
    EXPECT_TRUE(repository.findByDate(december29).empty());

    addTransaction(repository, localTime(2026, 12, 28, 12, 0, 0));
    addTransaction(repository, localTime(2026, 12, 30, 12, 0, 0));

    EXPECT_TRUE(repository.findByDate(2026y / 12 / 27).empty());
    EXPECT_TRUE(repository.findByDate(december29).empty());
    EXPECT_TRUE(repository.findByDate(2026y / 12 / 31).empty());
}

TEST(TransactionRepositoryTest, UsesLastTimestampWhenClockWasSetBack) {
    // Arrange
    bib::TransactionRepository repository;
    const auto last = localTime(2026, 12, 29, 14, 0, 0);
    addTransaction(repository, last);

    // Act: Die Uhr steht jetzt einen Tag früher, danach geht sie wieder richtig.
    addTransaction(repository, localTime(2026, 12, 28, 14, 0, 0));
    addTransaction(repository, last + 1h);

    // Assert
    EXPECT_EQ(repository.transactions()[1].timestamp, last);
    EXPECT_EQ(repository.transactions()[2].timestamp, last + 1h);
    EXPECT_TRUE(repository.findByDate(december28).empty());
    EXPECT_EQ(idsOf(repository.findByDate(december29)), (Ids{1, 2, 3}));
}

TEST(TransactionRepositoryTest, FindsTimeOfLatestLend) {
    // Arrange: Buch 7 wird zweimal ausgeliehen, dazwischen und danach passiert anderes.
    bib::TransactionRepository repository;
    const auto firstLend = localTime(2026, 12, 1, 10, 0, 0);
    const auto secondLend = localTime(2026, 12, 15, 10, 0, 0);
    addTransaction(repository, firstLend, bib::TransactionType::Lend, 7);
    addTransaction(repository, firstLend + 24h, bib::TransactionType::Return, 7);
    addTransaction(repository, secondLend, bib::TransactionType::Lend, 7);
    addTransaction(repository, secondLend + 24h, bib::TransactionType::Return, 7);
    addTransaction(repository, secondLend + 48h, bib::TransactionType::Lend, 8);

    // Act
    const auto lastLend = repository.lastLendOf(7);

    // Assert
    ASSERT_TRUE(lastLend.has_value());
    EXPECT_EQ(*lastLend, secondLend);
}

TEST(TransactionRepositoryTest, HasNoLastLendForBookNeverLent) {
    bib::TransactionRepository repository;
    EXPECT_FALSE(repository.lastLendOf(7).has_value());

    addTransaction(repository, localTime(2026, 12, 1, 10, 0, 0), bib::TransactionType::Lend, 8);

    EXPECT_FALSE(repository.lastLendOf(7).has_value());
}

TEST(TransactionRepositoryTest, TakesBackLastAddIncludingId) {
    bib::TransactionRepository repository;
    addTransaction(repository, localTime(2026, 12, 29, 9, 0, 0));
    addTransaction(repository, localTime(2026, 12, 29, 10, 0, 0));

    repository.undoAdd();

    EXPECT_EQ(idsOf(repository.transactions()), (Ids{1}));
    EXPECT_EQ(repository.nextId(), 2u);
}
