#include <gtest/gtest.h>

#include <chrono>

#include "FailingStorage.hpp"
#include "MemoryStorage.hpp"
#include "bib/Book.hpp"
#include "bib/ErrorCode.hpp"
#include "bib/IStorage.hpp"
#include "bib/Member.hpp"
#include "bib/Transaction.hpp"

namespace {
    constexpr std::chrono::sys_seconds fixedTime{std::chrono::seconds{86400}};

    std::chrono::sys_seconds fixedClock() {
        return fixedTime;
    }
}

TEST(MemoryStorageTest, StartsEmptyWithFirstIdOne) {
    bib::MemoryStorage storage(fixedClock);

    const auto result = storage.loadAll();

    ASSERT_TRUE(result.ok());
    EXPECT_TRUE(result.value()->books.items.empty());
    EXPECT_EQ(result.value()->books.nextId, 1u);
    EXPECT_TRUE(result.value()->members.items.empty());
    EXPECT_EQ(result.value()->members.nextId, 1u);
    EXPECT_TRUE(result.value()->transactions.items.empty());
    EXPECT_EQ(result.value()->transactions.nextId, 1u);
}

TEST(MemoryStorageTest, LoadsWhatWasSaved) {
    bib::MemoryStorage memoryStorage(fixedClock);
    // Ab hier nur über die Schnittstelle, wie später LibraryService.
    bib::IStorage& storage = memoryStorage;
    bib::Book book(1, "9783161484100", "Momo", "Michael Ende", 1973);
    book.lendTo(42);
    const bib::Member member(42, "Erika", "Mustermann", "erika@example.org");
    bib::Transaction transaction;
    transaction.id = 7;
    transaction.bookTitle = "Momo";

    // Verschiedene nächste IDs, damit eine Verwechslung auffällt.
    ASSERT_TRUE(storage.saveBooks({book}, 2).ok());
    ASSERT_TRUE(storage.saveMembers({member}, 43).ok());
    ASSERT_TRUE(storage.saveTransactions({transaction}, 8).ok());
    const auto result = storage.loadAll();

    ASSERT_TRUE(result.ok());
    const auto& books = result.value()->books;
    ASSERT_EQ(books.items.size(), 1u);
    EXPECT_EQ(books.items[0].title(), "Momo");
    EXPECT_EQ(books.items[0].borrowerId(), 42u);
    EXPECT_EQ(books.nextId, 2u);

    const auto& members = result.value()->members;
    ASSERT_EQ(members.items.size(), 1u);
    EXPECT_EQ(members.items[0].lastName(), "Mustermann");
    EXPECT_EQ(members.nextId, 43u);

    const auto& transactions = result.value()->transactions;
    ASSERT_EQ(transactions.items.size(), 1u);
    EXPECT_EQ(transactions.items[0].bookTitle, "Momo");
    EXPECT_EQ(transactions.nextId, 8u);
}

TEST(MemoryStorageTest, ReplacesPreviousList) {
    bib::MemoryStorage storage(fixedClock);
    const bib::Book momo(1, "9783161484100", "Momo", "Michael Ende", 1973);
    const bib::Book emil(2, "9783161484100", "Emil", "Erich Kästner", 1929);

    ASSERT_TRUE(storage.saveBooks({momo, emil}, 3).ok());
    ASSERT_TRUE(storage.saveBooks({emil}, 3).ok());
    const auto result = storage.loadAll();

    ASSERT_TRUE(result.ok());
    ASSERT_EQ(result.value()->books.items.size(), 1u);
    EXPECT_EQ(result.value()->books.items[0].title(), "Emil");
}

TEST(MemoryStorageTest, ReturnsTimeOfSaving) {
    bib::MemoryStorage storage(fixedClock);

    EXPECT_EQ(storage.saveBooks({}, 1).value(), fixedTime);
    EXPECT_EQ(storage.saveMembers({}, 1).value(), fixedTime);
    EXPECT_EQ(storage.saveTransactions({}, 1).value(), fixedTime);
}

TEST(FailingStorageTest, ReportsStorageErrorOnEverySave) {
    bib::FailingStorage failingStorage;
    bib::IStorage& storage = failingStorage;

    EXPECT_EQ(storage.saveBooks({}, 1).code(), bib::ErrorCode::StorageError);
    EXPECT_EQ(storage.saveMembers({}, 1).code(), bib::ErrorCode::StorageError);
    EXPECT_EQ(storage.saveTransactions({}, 1).code(), bib::ErrorCode::StorageError);
}
