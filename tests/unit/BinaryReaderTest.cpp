#include <gtest/gtest.h>

#include <cstdint>
#include <limits>
#include <optional>
#include <string>
#include <vector>

#include "bib/BinaryReader.hpp"
#include "bib/BinaryWriter.hpp"

namespace {
    using Bytes = std::vector<std::uint8_t>;
}

TEST(BinaryReaderTest, ReadsU32InLittleEndian) {
    const Bytes bytes{0x78, 0x56, 0x34, 0x12};
    bib::BinaryReader reader(bytes);

    EXPECT_EQ(reader.readU32(), 0x12345678u);
}

TEST(BinaryReaderTest, ReadsWrittenValuesInSameOrder) {
    bib::BinaryWriter writer;
    writer.writeU8(1);
    writer.writeU16(1925);
    writer.writeU32(1042);
    writer.writeI64(86400);

    bib::BinaryReader reader(writer.bytes());

    EXPECT_EQ(reader.readU8(), 1);
    EXPECT_EQ(reader.readU16(), 1925);
    EXPECT_EQ(reader.readU32(), 1042u);
    EXPECT_EQ(reader.readI64(), 86400);
}

TEST(BinaryReaderTest, ReadsLimitsOfEachWidth) {
    constexpr auto maxU8 = std::numeric_limits<std::uint8_t>::max();
    constexpr auto maxU16 = std::numeric_limits<std::uint16_t>::max();
    constexpr auto maxU32 = std::numeric_limits<std::uint32_t>::max();
    constexpr auto minI64 = std::numeric_limits<std::int64_t>::min();
    constexpr auto maxI64 = std::numeric_limits<std::int64_t>::max();
    bib::BinaryWriter writer;
    writer.writeU8(maxU8);
    writer.writeU16(maxU16);
    writer.writeU32(maxU32);
    writer.writeI64(minI64);
    writer.writeI64(-1);
    writer.writeI64(maxI64);

    bib::BinaryReader reader(writer.bytes());

    EXPECT_EQ(reader.readU8(), maxU8);
    EXPECT_EQ(reader.readU16(), maxU16);
    EXPECT_EQ(reader.readU32(), maxU32);
    EXPECT_EQ(reader.readI64(), minI64);
    EXPECT_EQ(reader.readI64(), -1);
    EXPECT_EQ(reader.readI64(), maxI64);
}

TEST(BinaryReaderTest, ReturnsNothingWhenBytesAreMissing) {
    // Für jede Breite fehlt genau ein Byte.
    const Bytes bytes(7);

    EXPECT_EQ(bib::BinaryReader({}).readU8(), std::nullopt);
    EXPECT_EQ(bib::BinaryReader({bytes.data(), 1}).readU16(), std::nullopt);
    EXPECT_EQ(bib::BinaryReader({bytes.data(), 3}).readU32(), std::nullopt);
    EXPECT_EQ(bib::BinaryReader({bytes.data(), 7}).readI64(), std::nullopt);
}

TEST(BinaryReaderTest, ReadsWrittenStrings) {
    const std::string withNull("a\0b", 3);
    bib::BinaryWriter writer;
    writer.writeString("");
    writer.writeString("Größe");
    writer.writeString(withNull);
    writer.writeU8(7);

    bib::BinaryReader reader(writer.bytes());

    EXPECT_EQ(reader.readString(), "");
    EXPECT_EQ(reader.readString(), "Größe");
    EXPECT_EQ(reader.readString(), withNull);
    EXPECT_EQ(reader.readU8(), 7);
}

TEST(BinaryReaderTest, RejectsStringLengthOneByteTooLarge) {
    // Die Länge 3 ist angegeben, es folgen aber nur zwei Bytes.
    const Bytes bytes{0x03, 0x00, 0x00, 0x00, 'a', 'b'};
    bib::BinaryReader reader(bytes);

    EXPECT_EQ(reader.readString(), std::nullopt);
    // Es wurde nichts verbraucht, auch nicht die Längenangabe.
    EXPECT_EQ(reader.readU32(), 3u);
}

TEST(BinaryReaderTest, RejectsLargestStringLength) {
    const Bytes bytes{0xFF, 0xFF, 0xFF, 0xFF, 'a', 'b'};

    EXPECT_EQ(bib::BinaryReader(bytes).readString(), std::nullopt);
}

TEST(BinaryReaderTest, RejectsIncompleteStringLength) {
    const Bytes bytes{0x01, 0x00, 0x00};

    EXPECT_EQ(bib::BinaryReader(bytes).readString(), std::nullopt);
}
