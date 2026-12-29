#include <chrono>

#include <gtest/gtest.h>

#include "bib/Book.hpp"
#include "bib/Member.hpp"
#include "bib/Transaction.hpp"

TEST(TransactionTest, StoresAllFields) {
    const std::chrono::sys_seconds timestamp{std::chrono::seconds{86400}};

    bib::Transaction transaction{
        .id = 7,
        .type = bib::TransactionType::Return,
        .bookId = 1,
        .memberId = 42,
        .timestamp = timestamp,
        .bookTitle = "Der Process",
        .memberName = "Erika Mustermann",
    };

    EXPECT_EQ(transaction.id, 7);
    EXPECT_EQ(transaction.type, bib::TransactionType::Return);
    EXPECT_EQ(transaction.bookId, 1);
    EXPECT_EQ(transaction.memberId, 42);
    EXPECT_EQ(transaction.timestamp.time_since_epoch().count(), 86400);
    EXPECT_EQ(transaction.bookTitle, "Der Process");
    EXPECT_EQ(transaction.memberName, "Erika Mustermann");
}

TEST(TransactionTest, KeepsTitleAndNameAfterChange) {
    bib::Book book(1, "9783161484100", "Alter Titel", "Franz Kafka", 1925);
    bib::Member member(42, "Erika", "Mustermann", "erika@example.org");

    bib::Transaction transaction{
        .id = 7,
        .type = bib::TransactionType::Lend,
        .bookId = book.id(),
        .memberId = member.id(),
        .timestamp = std::chrono::sys_seconds{std::chrono::seconds{86400}},
        .bookTitle = book.title(),
        .memberName = member.firstName() + " " + member.lastName(),
    };

    book = bib::Book(1, "9783161484100", "Neuer Titel", "Franz Kafka", 1925);
    member = bib::Member(42, "Erika", "Musterfrau", "erika@example.org");

    EXPECT_EQ(book.title(), "Neuer Titel");
    EXPECT_EQ(member.lastName(), "Musterfrau");
    EXPECT_EQ(transaction.bookTitle, "Alter Titel");
    EXPECT_EQ(transaction.memberName, "Erika Mustermann");
}
