#include <gtest/gtest.h>

#include "bib/SearchForm.hpp"

TEST(SearchFormTest, LowersUmlauts) {
    EXPECT_EQ(bib::toSearchForm("ÄRGER"), "ärger");
}

TEST(SearchFormTest, LowersAccentedLetters) {
    EXPECT_EQ(bib::toSearchForm("Émile"), "émile");
}

TEST(SearchFormTest, TreatsEszettLikeDoubleS) {
    EXPECT_EQ(bib::toSearchForm("Straße"), "strasse");
    EXPECT_EQ(bib::toSearchForm("STRASSE"), "strasse");
}

TEST(SearchFormTest, ComposesDecomposedUmlaut) {
    // "A" mit kombinierendem Trema (CC 88) wird zu einem einzigen Zeichen "ä" (C3 A4).
    EXPECT_EQ(bib::toSearchForm("A\xCC\x88"), "\xC3\xA4");
}

TEST(SearchFormTest, KeepsEmptyText) {
    EXPECT_EQ(bib::toSearchForm(""), "");
}

TEST(SearchFormTest, KeepsInvalidUtf8) {
    // C3 kündigt ein zweites Byte an, das hier fehlt.
    EXPECT_EQ(bib::toSearchForm("Kafka\xC3"), "Kafka\xC3");
}
