//
// Created by Luca Argentino on 28.12.2026.
//

#include <gtest/gtest.h>
#include "bib/Book.hpp"
TEST(BookTest, StoresAllFields) {
    bib::Book book(1, "9783161484100", "Der Process", "Franz Kafka", 1925);

    EXPECT_EQ(book.id(), 1);
    EXPECT_EQ(book.isbn(), "9783161484100");
    EXPECT_EQ(book.title(), "Der Process");
    EXPECT_EQ(book.author(), "Franz Kafka");
    EXPECT_EQ(book.year(), 1925);
}

TEST(BookTest, IsAvailableWhenCreated) {
    bib::Book book(1, "9783161484100", "Der Process", "Franz Kafka", 1925);

    EXPECT_EQ(book.status(), bib::BookStatus::Available);
    EXPECT_EQ(book.borrowerId(), 0);
    EXPECT_TRUE(book.isAvailable());
}

TEST(BookTest, IsLentAfterLendTo) {
    bib::Book book(1, "9783161484100", "Der Process", "Franz Kafka", 1925);
    book.lendTo(42);

    EXPECT_EQ(book.status(), bib::BookStatus::Lent);
    EXPECT_EQ(book.borrowerId(), 42);
    EXPECT_FALSE(book.isAvailable());
}


TEST(BookTest, IsAvailableAfterMarkReturned) {
    bib::Book book(1, "9783161484100", "Der Process", "Franz Kafka", 1925);
    book.lendTo(42);
    book.markReturned();

    EXPECT_EQ(book.status(), bib::BookStatus::Available);
    EXPECT_EQ(book.borrowerId(), 0);
    EXPECT_TRUE(book.isAvailable());
}

TEST(BookTest, StaysAvailableWhenLentToZero) {
    bib::Book book(1, "9783161484100", "Der Process", "Franz Kafka", 1925);
    book.lendTo(0);

    EXPECT_EQ(book.status(), bib::BookStatus::Available);
    EXPECT_EQ(book.borrowerId(), 0);
    EXPECT_TRUE(book.isAvailable());
}
