#include <gtest/gtest.h>

#include "bib/Member.hpp"

TEST(MemberTest, StoresAllFields) {
    bib::Member member(42, "Erika", "Mustermann", "erika@example.org");

    EXPECT_EQ(member.id(), 42);
    EXPECT_EQ(member.firstName(), "Erika");
    EXPECT_EQ(member.lastName(), "Mustermann");
    EXPECT_EQ(member.email(), "erika@example.org");
}
