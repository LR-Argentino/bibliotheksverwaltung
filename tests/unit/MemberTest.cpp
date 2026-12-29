#include <gtest/gtest.h>

#include "bib/Member.hpp"

TEST(MemberTest, StoresAllFields) {
    bib::Member member(42, "Erika", "Mustermann", "erika@example.org");

    EXPECT_EQ(member.id(), 42);
    EXPECT_EQ(member.firstName(), "Erika");
    EXPECT_EQ(member.lastName(), "Mustermann");
    EXPECT_EQ(member.email(), "erika@example.org");
}

TEST(MemberTest, HasSearchKeyWhenCreated) {
    const bib::Member member(42, "Erika", "Mustermann", "erika@example.org");

    EXPECT_EQ(member.searchKey(), "erika\nmustermann\nerika@example.org");
}

TEST(MemberTest, EditChangesAllFields) {
    bib::Member member(42, "Erika", "Mustermann", "erika@example.org");

    member.edit("Jörg", "Weiß", "joerg@example.org");

    EXPECT_EQ(member.id(), 42);
    EXPECT_EQ(member.firstName(), "Jörg");
    EXPECT_EQ(member.lastName(), "Weiß");
    EXPECT_EQ(member.email(), "joerg@example.org");
}

TEST(MemberTest, EditUpdatesSearchKey) {
    bib::Member member(42, "Erika", "Mustermann", "erika@example.org");

    member.edit("Jörg", "Weiß", "joerg@example.org");

    EXPECT_EQ(member.searchKey(), "jörg\nweiss\njoerg@example.org");
}
