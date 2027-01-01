#include <gtest/gtest.h>

#include <filesystem>
#include <string>

#include "TestFiles.hpp"
#include "bib/BinaryReader.hpp"
#include "bib/BinaryWriter.hpp"

namespace {
    using bib::test::Bytes;

    class BinaryFileTest : public bib::test::TemporaryFolderTest {};
}

// Ohne std::ios::binary macht Windows aus dem Byte 0A die zwei Bytes 0D 0A.
TEST_F(BinaryFileTest, KeepsLengthTenAsSingleByte) {
    const std::string text = "0123456789";
    const std::filesystem::path file = root_ / "text.dat";
    bib::BinaryWriter writer;
    writer.writeString(text);

    ASSERT_NO_FATAL_FAILURE(bib::test::writeBytes(file, writer.bytes()));
    const Bytes content = bib::test::readBytes(file);

    EXPECT_EQ(content, (Bytes{0x0A, 0x00, 0x00, 0x00, '0', '1', '2', '3', '4', '5', '6', '7', '8', '9'}));
    EXPECT_EQ(bib::BinaryReader(content).readString(), text);
}
