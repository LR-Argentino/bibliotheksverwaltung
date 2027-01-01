#include <gtest/gtest.h>

#include <filesystem>
#include <optional>
#include <string>

#include "TestFiles.hpp"
#include "bib/BinaryStorage.hpp"
#include "bib/BinaryWriter.hpp"
#include "bib/FileHeader.hpp"

namespace {
    using bib::test::Bytes;

    // Kopf einer Buchdatei: Version 1, nächste freie ID 3, zwei Bücher.
    const Bytes bookHeaderBytes{
        'B', 'I', 'B', 'B',
        0x01, 0x00,
        0x03, 0x00, 0x00, 0x00,
        0x02, 0x00, 0x00, 0x00,
    };

    Bytes headerBytes(const bib::FileHeader& header) {
        bib::BinaryWriter writer;
        bib::writeHeader(writer, header);
        return writer.bytes();
    }

    class FileHeaderFileTest : public bib::test::TemporaryFolderTest {
    protected:
        const std::filesystem::path path_ = root_ / "kopf.dat";
    };
}

TEST(FileHeaderTest, WritesFieldsInFixedOrder) {
    const bib::FileHeader header{.signature = bib::bookSignature, .nextId = 3, .count = 2};

    EXPECT_EQ(headerBytes(header), bookHeaderBytes);
}

TEST(FileHeaderTest, StartsWithSignatureOfEachStore) {
    const Bytes books = headerBytes({.signature = bib::bookSignature});
    const Bytes members = headerBytes({.signature = bib::memberSignature});
    const Bytes transactions = headerBytes({.signature = bib::transactionSignature});

    EXPECT_EQ(std::string(books.begin(), books.begin() + 4), "BIBB");
    EXPECT_EQ(std::string(members.begin(), members.begin() + 4), "BIBM");
    EXPECT_EQ(std::string(transactions.begin(), transactions.begin() + 4), "BIBT");
}

TEST_F(FileHeaderFileTest, ReadsHeaderFromFile) {
    ASSERT_NO_FATAL_FAILURE(bib::test::writeBytes(path_, bookHeaderBytes));

    const std::optional<bib::FileHeader> header = bib::BinaryStorage::readHeader(path_);

    ASSERT_TRUE(header.has_value());
    EXPECT_EQ(header->signature, bib::bookSignature);
    EXPECT_EQ(header->version, 1);
    EXPECT_EQ(header->nextId, 3u);
    EXPECT_EQ(header->count, 2u);
}

TEST_F(FileHeaderFileTest, ReturnsNothingForIncompleteHeader) {
    // Ein Byte zu wenig.
    ASSERT_NO_FATAL_FAILURE(bib::test::writeBytes(path_, Bytes(bookHeaderBytes.begin(), bookHeaderBytes.end() - 1)));

    EXPECT_FALSE(bib::BinaryStorage::readHeader(path_).has_value());
}

TEST_F(FileHeaderFileTest, ReturnsNothingForMissingFile) {
    EXPECT_FALSE(bib::BinaryStorage::readHeader(path_).has_value());
}
