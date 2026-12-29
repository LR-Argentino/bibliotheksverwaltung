#include <gtest/gtest.h>

#include "bib/BookInput.hpp"
#include "bib/MemberInput.hpp"

template <typename T>
concept HasId = requires(T value) { value.id; };

TEST(BookInputTest, KeepsRawText) {
    const bib::BookInput input{
        .isbn = "978-3-16-148410-0",
        .title = " Der Process ",
        .author = "Franz Kafka",
        .year = " 19x5 ",
    };

    EXPECT_EQ(input.isbn, "978-3-16-148410-0");
    EXPECT_EQ(input.title, " Der Process ");
    EXPECT_EQ(input.author, "Franz Kafka");
    EXPECT_EQ(input.year, " 19x5 ");
}

TEST(BookInputTest, HasNoId) {
    EXPECT_FALSE(HasId<bib::BookInput>);
}

TEST(MemberInputTest, KeepsRawText) {
    const bib::MemberInput input{
        .firstName = " Erika ",
        .lastName = "Mustermann",
        .email = "keine E-Mail",
    };

    EXPECT_EQ(input.firstName, " Erika ");
    EXPECT_EQ(input.lastName, "Mustermann");
    EXPECT_EQ(input.email, "keine E-Mail");
}

TEST(MemberInputTest, HasNoId) {
    EXPECT_FALSE(HasId<bib::MemberInput>);
}
