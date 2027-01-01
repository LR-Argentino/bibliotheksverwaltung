#include <gtest/gtest.h>

#include <cstdint>
#include <vector>

#include "bib/BinaryWriter.hpp"

namespace {
    using Bytes = std::vector<std::uint8_t>;
}

TEST(BinaryWriterTest, StartsEmpty) {
    const bib::BinaryWriter writer;

    EXPECT_TRUE(writer.bytes().empty());
}

TEST(BinaryWriterTest, WritesU8AsOneByte) {
    bib::BinaryWriter writer;

    writer.writeU8(1);

    EXPECT_EQ(writer.bytes(), (Bytes{0x01}));
}

TEST(BinaryWriterTest, WritesU16AsTwoBytesInLittleEndian) {
    bib::BinaryWriter writer;

    writer.writeU16(1925); // 0x0785

    EXPECT_EQ(writer.bytes(), (Bytes{0x85, 0x07}));
}

TEST(BinaryWriterTest, WritesU32AsFourBytesInLittleEndian) {
    bib::BinaryWriter writer;

    // Vier verschiedene Bytes, damit jede Vertauschung auffällt.
    writer.writeU32(0x12345678);

    EXPECT_EQ(writer.bytes(), (Bytes{0x78, 0x56, 0x34, 0x12}));
}

TEST(BinaryWriterTest, KeepsFixedWidthForSmallNumbers) {
    bib::BinaryWriter writer;

    writer.writeU32(3);

    EXPECT_EQ(writer.bytes(), (Bytes{0x03, 0x00, 0x00, 0x00}));
}

TEST(BinaryWriterTest, WritesI64AsEightBytesInLittleEndian) {
    bib::BinaryWriter writer;

    writer.writeI64(86400); // 0x15180, der 2.1.1970, 00:00:00 UTC

    EXPECT_EQ(writer.bytes(), (Bytes{0x80, 0x51, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

TEST(BinaryWriterTest, AppendsValuesInCallOrder) {
    bib::BinaryWriter writer;

    writer.writeU8(1);
    writer.writeU16(2);
    writer.writeU32(3);

    EXPECT_EQ(writer.bytes(), (Bytes{0x01, 0x02, 0x00, 0x03, 0x00, 0x00, 0x00}));
}

TEST(BinaryWriterTest, WritesEmptyStringAsLengthZero) {
    bib::BinaryWriter writer;

    writer.writeString("");

    EXPECT_EQ(writer.bytes(), (Bytes{0x00, 0x00, 0x00, 0x00}));
}

TEST(BinaryWriterTest, WritesStringLengthInBytesWithoutTerminator) {
    bib::BinaryWriter writer;

    // "Ä" ist ein Zeichen, belegt in UTF-8 aber die zwei Bytes C3 84.
    writer.writeString("Ä");

    EXPECT_EQ(writer.bytes(), (Bytes{0x02, 0x00, 0x00, 0x00, 0xC3, 0x84}));
}
