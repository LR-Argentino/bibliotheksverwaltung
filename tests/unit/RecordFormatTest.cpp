#include <gtest/gtest.h>

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

#include "bib/BinaryReader.hpp"
#include "bib/BinaryWriter.hpp"
#include "bib/Book.hpp"
#include "bib/Member.hpp"
#include "bib/RecordFormat.hpp"
#include "bib/Transaction.hpp"

namespace {
    using Bytes = std::vector<std::uint8_t>;

    bib::Book lentBook() {
        bib::Book book(1, "123", "Ä", "Al", 1925);
        book.lendTo(42);
        return book;
    }

    bib::Transaction returnOnSecondOfJanuary1970() {
        return {
            .id = 7,
            .type = bib::TransactionType::Return,
            .bookId = 1,
            .memberId = 42,
            .timestamp = std::chrono::sys_seconds{std::chrono::seconds{86400}},
            .bookTitle = "Ä",
            .memberName = "Al",
        };
    }

    // Jeder gekürzte Datensatz muss abgelehnt werden, egal an welcher Stelle er endet.
    template <typename Read>
    void expectEveryTruncationRejected(const Bytes& bytes, Read read) {
        for (std::size_t size = 0; size < bytes.size(); ++size) {
            bib::BinaryReader reader(std::span(bytes).first(size));
            EXPECT_FALSE(read(reader).has_value()) << "bei " << size << " Byte";
        }
    }
}

TEST(RecordFormatTest, WritesBookFieldsInFixedOrderWithoutSearchKey) {
    bib::BinaryWriter writer;

    bib::writeBook(writer, lentBook());

    EXPECT_EQ(writer.bytes(), (Bytes{
        0x01, 0x00, 0x00, 0x00,                // id
        0x03, 0x00, 0x00, 0x00, '1', '2', '3', // isbn
        0x02, 0x00, 0x00, 0x00, 0xC3, 0x84,    // title
        0x02, 0x00, 0x00, 0x00, 'A', 'l',      // author
        0x85, 0x07,                            // year
        0x01,                                  // status
        0x2A, 0x00, 0x00, 0x00,                // borrowerId
    }));
}

TEST(RecordFormatTest, WritesMemberFieldsInFixedOrderWithoutSearchKey) {
    bib::BinaryWriter writer;

    bib::writeMember(writer, bib::Member(42, "Al", "Ä", "a@b"));

    EXPECT_EQ(writer.bytes(), (Bytes{
        0x2A, 0x00, 0x00, 0x00,                // id
        0x02, 0x00, 0x00, 0x00, 'A', 'l',      // firstName
        0x02, 0x00, 0x00, 0x00, 0xC3, 0x84,    // lastName
        0x03, 0x00, 0x00, 0x00, 'a', '@', 'b', // email
    }));
}

TEST(RecordFormatTest, WritesTransactionFieldsInFixedOrder) {
    bib::BinaryWriter writer;

    bib::writeTransaction(writer, returnOnSecondOfJanuary1970());

    EXPECT_EQ(writer.bytes(), (Bytes{
        0x07, 0x00, 0x00, 0x00,                         // id
        0x01,                                           // type
        0x01, 0x00, 0x00, 0x00,                         // bookId
        0x2A, 0x00, 0x00, 0x00,                         // memberId
        0x80, 0x51, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, // timestamp 86400
        0x02, 0x00, 0x00, 0x00, 0xC3, 0x84,             // bookTitle
        0x02, 0x00, 0x00, 0x00, 'A', 'l',               // memberName
    }));
}

TEST(RecordFormatTest, ReadsWrittenBookAndCreatesSearchKey) {
    const bib::Book book = lentBook();
    bib::BinaryWriter writer;
    bib::writeBook(writer, book);
    bib::BinaryReader reader(writer.bytes());

    const auto loaded = bib::readBook(reader);

    ASSERT_TRUE(loaded.has_value());
    EXPECT_EQ(loaded->id(), 1u);
    EXPECT_EQ(loaded->isbn(), "123");
    EXPECT_EQ(loaded->title(), "Ä");
    EXPECT_EQ(loaded->author(), "Al");
    EXPECT_EQ(loaded->year(), 1925);
    EXPECT_EQ(loaded->borrowerId(), 42u);
    EXPECT_EQ(loaded->searchKey(), book.searchKey());
    EXPECT_TRUE(reader.atEnd());
}

TEST(RecordFormatTest, KeepsAvailableBookAvailable) {
    bib::BinaryWriter writer;
    bib::writeBook(writer, bib::Book(1, "123", "Momo", "Al", 1973));
    bib::BinaryReader reader(writer.bytes());

    const auto loaded = bib::readBook(reader);

    ASSERT_TRUE(loaded.has_value());
    EXPECT_TRUE(loaded->isAvailable());
}

TEST(RecordFormatTest, ReadsWrittenMemberAndCreatesSearchKey) {
    const bib::Member member(42, "Erika", "Mustermann", "erika@example.org");
    bib::BinaryWriter writer;
    bib::writeMember(writer, member);
    bib::BinaryReader reader(writer.bytes());

    const auto loaded = bib::readMember(reader);

    ASSERT_TRUE(loaded.has_value());
    EXPECT_EQ(loaded->id(), 42u);
    EXPECT_EQ(loaded->firstName(), "Erika");
    EXPECT_EQ(loaded->lastName(), "Mustermann");
    EXPECT_EQ(loaded->email(), "erika@example.org");
    EXPECT_EQ(loaded->searchKey(), member.searchKey());
    EXPECT_TRUE(reader.atEnd());
}

TEST(RecordFormatTest, ReadsWrittenTransaction) {
    const bib::Transaction transaction = returnOnSecondOfJanuary1970();
    bib::BinaryWriter writer;
    bib::writeTransaction(writer, transaction);
    bib::BinaryReader reader(writer.bytes());

    const auto loaded = bib::readTransaction(reader);

    ASSERT_TRUE(loaded.has_value());
    EXPECT_EQ(loaded->id, 7u);
    EXPECT_EQ(loaded->type, bib::TransactionType::Return);
    EXPECT_EQ(loaded->bookId, 1u);
    EXPECT_EQ(loaded->memberId, 42u);
    EXPECT_EQ(loaded->timestamp, transaction.timestamp);
    EXPECT_EQ(loaded->bookTitle, "Ä");
    EXPECT_EQ(loaded->memberName, "Al");
    EXPECT_TRUE(reader.atEnd());
}

TEST(RecordFormatTest, RejectsTruncatedRecords) {
    bib::BinaryWriter book;
    bib::writeBook(book, lentBook());
    bib::BinaryWriter member;
    bib::writeMember(member, bib::Member(42, "Al", "Ä", "a@b"));
    bib::BinaryWriter transaction;
    bib::writeTransaction(transaction, returnOnSecondOfJanuary1970());

    expectEveryTruncationRejected(book.bytes(), bib::readBook);
    expectEveryTruncationRejected(member.bytes(), bib::readMember);
    expectEveryTruncationRejected(transaction.bytes(), bib::readTransaction);
}

TEST(RecordFormatTest, RejectsUnknownTransactionType) {
    bib::BinaryWriter writer;
    bib::writeTransaction(writer, returnOnSecondOfJanuary1970());
    Bytes bytes = writer.bytes();
    bytes[4] = 2; // type steht direkt nach der 4 Byte großen id
    bib::BinaryReader reader(bytes);

    EXPECT_FALSE(bib::readTransaction(reader).has_value());
}
