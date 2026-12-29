#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "bib/ErrorCode.hpp"
#include "bib/FieldError.hpp"
#include "bib/Result.hpp"

TEST(ResultTest, SuccessHasValue) {
    const auto result = bib::Result<int>::success(1042);

    EXPECT_TRUE(result.ok());
    EXPECT_EQ(result.code(), bib::ErrorCode::Ok);
    EXPECT_TRUE(result.message().empty());
    EXPECT_TRUE(result.fieldErrors().empty());
    ASSERT_TRUE(result.value().has_value());
    EXPECT_EQ(*result.value(), 1042);
}

TEST(ResultTest, FailureHasMessageButNoValue) {
    const auto result = bib::Result<int>::failure(bib::ErrorCode::InvalidInput, "Testmeldung");

    EXPECT_FALSE(result.ok());
    EXPECT_EQ(result.code(), bib::ErrorCode::InvalidInput);
    EXPECT_EQ(result.message(), "Testmeldung");
    EXPECT_TRUE(result.fieldErrors().empty());
    EXPECT_FALSE(result.value().has_value());
}

TEST(ResultTest, FailureKeepsAllFieldErrors) {
    const std::vector<bib::FieldError> errors{
        {.field = "title", .message = "Meldung zum Titel"},
        {.field = "year", .message = "Meldung zum Jahr"},
    };

    const auto result = bib::Result<int>::failure(bib::ErrorCode::InvalidInput, "Testmeldung", errors);

    ASSERT_EQ(result.fieldErrors().size(), 2);
    EXPECT_EQ(result.fieldErrors()[0].field, "title");
    EXPECT_EQ(result.fieldErrors()[0].message, "Meldung zum Titel");
    EXPECT_EQ(result.fieldErrors()[1].field, "year");
    EXPECT_EQ(result.fieldErrors()[1].message, "Meldung zum Jahr");
}

TEST(ResultTest, FailureWithOkBecomesInternalError) {
    const auto result = bib::Result<int>::failure(bib::ErrorCode::Ok, "Testmeldung");

    EXPECT_FALSE(result.ok());
    EXPECT_EQ(result.code(), bib::ErrorCode::InternalError);
    EXPECT_FALSE(result.value().has_value());
}
