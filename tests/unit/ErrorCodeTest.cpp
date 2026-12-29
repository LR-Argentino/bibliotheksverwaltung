#include <array>
#include <cstddef>

#include <gtest/gtest.h>

#include "bib/ErrorCode.hpp"

#pragma clang diagnostic push
#pragma clang diagnostic error "-Wswitch"
static bool isListed(bib::ErrorCode code) {
    switch (code) {
        case bib::ErrorCode::Ok:
        case bib::ErrorCode::InvalidInput:
        case bib::ErrorCode::NotFound:
        case bib::ErrorCode::BookNotAvailable:
        case bib::ErrorCode::BookNotLent:
        case bib::ErrorCode::HasOpenLoans:
        case bib::ErrorCode::StorageError:
        case bib::ErrorCode::CorruptFile:
        case bib::ErrorCode::InternalError:
            return true;
    }
    return false;
}
#pragma clang diagnostic pop

TEST(ErrorCodeTest, HasExactlyNineValues) {
    constexpr std::size_t expectedCount = 9;

    for (std::size_t i = 0; i < expectedCount; ++i) {
        EXPECT_TRUE(isListed(static_cast<bib::ErrorCode>(i))) << "Wert " << i;
    }
    EXPECT_FALSE(isListed(static_cast<bib::ErrorCode>(expectedCount)));
}
