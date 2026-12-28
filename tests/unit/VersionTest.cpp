#include <gtest/gtest.h>

#include "bib/Version.hpp"

  TEST(VersionTest, ReturnsCurrentVersion) {
    EXPECT_EQ(bib::version(), "0.1.0");
}