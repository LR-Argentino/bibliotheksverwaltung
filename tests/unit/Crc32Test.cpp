#include <gtest/gtest.h>

#include <cstdint>
#include <vector>

#include "bib/Crc32.hpp"

namespace {
    using Bytes = std::vector<std::uint8_t>;
}

// Der Prüfwert legt fest, welche der vielen CRC32-Varianten gemeint ist.
TEST(Crc32Test, MatchesKnownCheckValue) {
    const Bytes bytes{'1', '2', '3', '4', '5', '6', '7', '8', '9'};

    EXPECT_EQ(bib::crc32(bytes), 0xCBF43926u);
}

TEST(Crc32Test, ReturnsZeroForNoBytes) {
    const Bytes bytes;

    EXPECT_EQ(bib::crc32(bytes), 0u);
}

TEST(Crc32Test, DependsOnByteOrder) {
    const Bytes bytes{'A', 'l', 'i'};
    const Bytes swapped{'l', 'A', 'i'};

    EXPECT_NE(bib::crc32(bytes), bib::crc32(swapped));
}
