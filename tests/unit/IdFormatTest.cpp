#include <gtest/gtest.h>

#include "bib/ErrorCode.hpp"
#include "bib/IdFormat.hpp"

TEST(IdFormatTest, PadsBookIdToFiveDigits) {
    EXPECT_EQ(bib::formatBookId(1042), "B-01042");
    EXPECT_EQ(bib::formatBookId(7), "B-00007");
}

TEST(IdFormatTest, KeepsLongBookId) {
    EXPECT_EQ(bib::formatBookId(100000), "B-100000");
}

TEST(IdFormatTest, PadsMemberIdToFourDigits) {
    EXPECT_EQ(bib::formatMemberId(42), "A-0042");
}

TEST(IdFormatTest, KeepsLongMemberId) {
    EXPECT_EQ(bib::formatMemberId(10000), "A-10000");
}

TEST(IdFormatTest, ParsesBookId) {
    EXPECT_EQ(bib::parseBookId("B-01042").value(), 1042u);
    EXPECT_EQ(bib::parseBookId("1042").value(), 1042u);
    EXPECT_EQ(bib::parseBookId("b-1042").value(), 1042u);
}

TEST(IdFormatTest, ParsesMemberId) {
    EXPECT_EQ(bib::parseMemberId("A-0042").value(), 42u);
    EXPECT_EQ(bib::parseMemberId("42").value(), 42u);
    EXPECT_EQ(bib::parseMemberId("a-42").value(), 42u);
}

TEST(IdFormatTest, RejectsWrongPrefix) {
    EXPECT_EQ(bib::parseBookId("A-0042").code(), bib::ErrorCode::InvalidInput);
    EXPECT_EQ(bib::parseMemberId("B-01042").code(), bib::ErrorCode::InvalidInput);
}

TEST(IdFormatTest, RejectsMissingNumber) {
    EXPECT_EQ(bib::parseBookId("").code(), bib::ErrorCode::InvalidInput);
    EXPECT_EQ(bib::parseBookId("B-").code(), bib::ErrorCode::InvalidInput);
    EXPECT_EQ(bib::parseMemberId("").code(), bib::ErrorCode::InvalidInput);
    EXPECT_EQ(bib::parseMemberId("A-").code(), bib::ErrorCode::InvalidInput);
}

TEST(IdFormatTest, RejectsInvalidCharacters) {
    EXPECT_EQ(bib::parseBookId("B-12x").code(), bib::ErrorCode::InvalidInput);
    EXPECT_EQ(bib::parseBookId("B--5").code(), bib::ErrorCode::InvalidInput);
    EXPECT_EQ(bib::parseMemberId("A-12x").code(), bib::ErrorCode::InvalidInput);
    EXPECT_EQ(bib::parseMemberId("A--5").code(), bib::ErrorCode::InvalidInput);
}

TEST(IdFormatTest, RejectsZero) {
    EXPECT_EQ(bib::parseBookId("B-00000").code(), bib::ErrorCode::InvalidInput);
    EXPECT_EQ(bib::parseMemberId("A-0000").code(), bib::ErrorCode::InvalidInput);
}

TEST(IdFormatTest, RejectsNumberAboveUint32) {
    // 4294967295 ist die größte Zahl, die in uint32_t passt.
    EXPECT_EQ(bib::parseBookId("B-4294967295").value(), 4294967295u);
    EXPECT_EQ(bib::parseBookId("B-4294967296").code(), bib::ErrorCode::InvalidInput);
}

TEST(IdFormatTest, CleansInput) {
    EXPECT_EQ(bib::parseBookId(" B-01042\t").value(), 1042u);
    EXPECT_EQ(bib::parseMemberId(" A-0042\t").value(), 42u);
}

TEST(IdFormatTest, ExplainsMissingId) {
    EXPECT_EQ(bib::parseBookId("").message(), "Bitte geben Sie eine Buch-ID ein (B-…).");
    EXPECT_EQ(bib::parseMemberId("  ").message(), "Bitte geben Sie eine Ausweis-Nr. ein (A-…).");
}

TEST(IdFormatTest, ExplainsWrongPrefix) {
    EXPECT_EQ(bib::parseBookId("A-0042").message(),
              "‚A-0042‘ ist eine Ausweis-Nr. Bitte geben Sie eine Buch-ID ein (B-…).");
    EXPECT_EQ(bib::parseMemberId("B-01042").message(),
              "‚B-01042‘ ist eine Buch-ID. Bitte geben Sie eine Ausweis-Nr. ein (A-…).");
}

TEST(IdFormatTest, ExplainsInvalidNumber) {
    EXPECT_EQ(bib::parseBookId("B-12x").message(),
              "‚B-12x‘ ist keine gültige Buch-ID. Bitte prüfen Sie die Eingabe, z. B. B-01042.");
    EXPECT_EQ(bib::parseBookId("B-00000").message(),
              "‚B-00000‘ ist keine gültige Buch-ID. Bitte prüfen Sie die Eingabe, z. B. B-01042.");
    EXPECT_EQ(bib::parseMemberId("A-12x").message(),
              "‚A-12x‘ ist keine gültige Ausweis-Nr. Bitte prüfen Sie die Eingabe, z. B. A-0042.");
    EXPECT_EQ(bib::parseMemberId("A-0000").message(),
              "‚A-0000‘ ist keine gültige Ausweis-Nr. Bitte prüfen Sie die Eingabe, z. B. A-0042.");
}
