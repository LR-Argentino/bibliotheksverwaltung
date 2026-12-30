#include <gtest/gtest.h>

#include "bib/Messages.hpp"

TEST(MessagesTest, HasMessageForInvalidDate) {
    EXPECT_EQ(bib::invalidDateMessage, "Bitte geben Sie ein gültiges Datum ein.");
}

TEST(MessagesTest, HasMessageForLongSearchTerm) {
    EXPECT_EQ(bib::searchTermTooLongMessage, "Der Suchbegriff darf höchstens 100 Zeichen haben.");
}

TEST(MessagesTest, NamesFileThatCouldNotBeSaved) {
    EXPECT_EQ(bib::storageErrorMessage("buecher.dat"),
              "Die Änderung konnte nicht gespeichert werden (buecher.dat). "
              "Bitte prüfen Sie den Speicherplatz und versuchen Sie es erneut.");
}

TEST(MessagesTest, NamesCorruptFile) {
    EXPECT_EQ(bib::corruptFileMessage("ausleihende.dat"),
              "Die Datei ausleihende.dat ist beschädigt oder hat ein unbekanntes Format. "
              "Das Programm wird beendet, die Datei bleibt unverändert.");
}

TEST(MessagesTest, AddsVersionsForUnknownFormatVersion) {
    EXPECT_EQ(bib::unknownVersionMessage("buecher.dat", 2, 1),
              "Die Datei buecher.dat ist beschädigt oder hat ein unbekanntes Format. "
              "Das Programm wird beendet, die Datei bleibt unverändert. "
              "Die Datei hat die Formatversion 2, unterstützt wird Version 1.");
}
