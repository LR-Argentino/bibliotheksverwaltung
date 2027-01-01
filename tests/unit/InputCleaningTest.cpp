#include <gtest/gtest.h>

#include <string>

#include "bib/InputCleaning.hpp"

TEST(InputCleaningTest, RemovesSpacesAtBothEnds) {
    EXPECT_EQ(bib::cleanText("  Der Process  "), "Der Process");
}

TEST(InputCleaningTest, KeepsSpacesInside) {
    EXPECT_EQ(bib::cleanText("Der  Process"), "Der  Process");
}

TEST(InputCleaningTest, RemovesControlCharactersEverywhere) {
    EXPECT_EQ(bib::cleanText("\tDer Pro\ncess\x7F"), "Der Process");
}

TEST(InputCleaningTest, RemovesNullCharacter) {
    // Die Länge 6 ist nötig, weil ein Textliteral sonst beim ersten Nullzeichen endet.
    EXPECT_EQ(bib::cleanText(std::string("Kaf\0ka", 6)), "Kafka");
}

TEST(InputCleaningTest, RemovesSpacesHiddenByControlCharacters) {
    EXPECT_EQ(bib::cleanText("\t Kafka \t"), "Kafka");
}

TEST(InputCleaningTest, ReturnsEmptyTextForBlankInput) {
    EXPECT_EQ(bib::cleanText(""), "");
    EXPECT_EQ(bib::cleanText("   "), "");
    EXPECT_EQ(bib::cleanText(" \t\n "), "");
}

TEST(InputCleaningTest, KeepsUmlauts) {
    // "Ä" besteht aus den Bytes C3 84, beide sind keine Steuerzeichen.
    EXPECT_EQ(bib::cleanText(" Ärger "), "Ärger");
}

TEST(InputCleaningTest, KeepsHyphensInText) {
    EXPECT_EQ(bib::cleanText("Hans-Peter"), "Hans-Peter");
}

TEST(InputCleaningTest, RemovesHyphensFromIsbn) {
    EXPECT_EQ(bib::cleanIsbn("978-3-16-148410-0"), "9783161484100");
}

TEST(InputCleaningTest, RemovesSpacesAndControlCharactersFromIsbn) {
    EXPECT_EQ(bib::cleanIsbn(" 978-3-16-148410-0\t"), "9783161484100");
}

TEST(InputCleaningTest, UppercasesXInIsbn) {
    EXPECT_EQ(bib::cleanIsbn("0-8044-2957-x"), "080442957X");
}
