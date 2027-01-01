#ifndef BIBLIOTHEKSVERWALTUNG_MESSAGES_HPP
#define BIBLIOTHEKSVERWALTUNG_MESSAGES_HPP

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

// Meldungstexte für die Oberfläche, wörtlich aus der Spec "input-validation".
namespace bib {
    inline constexpr std::string_view titleMissingMessage = "Bitte geben Sie einen Titel ein.";
    inline constexpr std::string_view titleTooLongMessage = "Der Titel darf höchstens 200 Zeichen haben.";
    inline constexpr std::string_view authorMissingMessage = "Bitte geben Sie einen Autor ein.";
    inline constexpr std::string_view authorTooLongMessage = "Der Autor darf höchstens 100 Zeichen haben.";

    inline constexpr std::string_view isbnMissingMessage = "Bitte geben Sie eine ISBN ein.";
    inline constexpr std::string_view isbnLengthMessage = "Die ISBN muss 10 oder 13 Ziffern haben.";
    inline constexpr std::string_view isbnCheckDigitMessage =
        "Diese ISBN ist ungültig. Bitte prüfen Sie die Eingabe.";
    inline constexpr std::string_view isbnCharactersMessage =
        "Die ISBN darf nur Ziffern und Bindestriche enthalten, ein ‚X‘ nur als letzte Stelle einer ISBN-10.";

    inline constexpr std::string_view yearMissingMessage = "Bitte geben Sie ein Erscheinungsjahr ein.";
    std::string yearRangeMessage(int minYear, int maxYear);

    inline constexpr std::string_view firstNameMissingMessage = "Bitte geben Sie einen Vornamen ein.";
    inline constexpr std::string_view firstNameTooLongMessage = "Der Vorname darf höchstens 100 Zeichen haben.";
    inline constexpr std::string_view lastNameMissingMessage = "Bitte geben Sie einen Nachnamen ein.";
    inline constexpr std::string_view lastNameTooLongMessage = "Der Nachname darf höchstens 100 Zeichen haben.";

    inline constexpr std::string_view emailMissingMessage = "Bitte geben Sie eine E-Mail-Adresse ein.";
    inline constexpr std::string_view emailTooLongMessage = "Die E-Mail-Adresse darf höchstens 254 Zeichen haben.";
    inline constexpr std::string_view emailInvalidMessage =
        "Bitte geben Sie eine gültige E-Mail-Adresse ein, z. B. name@beispiel.de.";

    inline constexpr std::string_view bookIdMissingMessage = "Bitte geben Sie eine Buch-ID ein (B-…).";
    inline constexpr std::string_view memberIdMissingMessage = "Bitte geben Sie eine Ausweis-Nr. ein (A-…).";
    std::string bookIdExpectedMessage(std::string_view input);
    std::string memberIdExpectedMessage(std::string_view input);
    std::string bookIdInvalidMessage(std::string_view input);
    std::string memberIdInvalidMessage(std::string_view input);

    inline constexpr std::string_view invalidDateMessage = "Bitte geben Sie ein gültiges Datum ein.";
    inline constexpr std::string_view searchTermTooLongMessage = "Der Suchbegriff darf höchstens 100 Zeichen haben.";

    std::string bookNotFoundMessage(std::uint32_t bookId);
    std::string memberNotFoundMessage(std::uint32_t memberId);
    // lentSince ist das Datum der Ausleihe in Ortszeit.
    std::string bookAlreadyLentMessage(std::string_view title, std::uint32_t bookId, std::string_view memberName,
                                       std::uint32_t memberId, std::chrono::year_month_day lentSince);
    std::string bookNotLentMessage(std::string_view title);
    std::string lentBookDeletionMessage(std::string_view title);
    std::string openLoansMessage(std::string_view memberName, std::uint32_t memberId, std::size_t lentBooks);

    inline constexpr std::string_view internalErrorMessage =
        "Ein unerwarteter Fehler ist aufgetreten. Ihre Daten wurden nicht verändert.";
    std::string storageErrorMessage(std::string_view fileName);
    std::string corruptFileMessage(std::string_view fileName);
    std::string unknownVersionMessage(std::string_view fileName, std::uint16_t version,
                                      std::uint16_t supportedVersion);
}

#endif //BIBLIOTHEKSVERWALTUNG_MESSAGES_HPP
