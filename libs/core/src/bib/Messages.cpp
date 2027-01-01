#include "bib/Messages.hpp"

#include <format>

#include "bib/IdFormat.hpp"

namespace bib {
    namespace {
        // Zum Beispiel "07.12.2026".
        std::string formatDate(std::chrono::year_month_day date) {
            return std::format("{:02}.{:02}.{:04}", static_cast<unsigned>(date.day()),
                               static_cast<unsigned>(date.month()), static_cast<int>(date.year()));
        }
    }

    std::string yearRangeMessage(int minYear, int maxYear) {
        return std::format("Das Erscheinungsjahr muss zwischen {} und {} liegen.", minYear, maxYear);
    }

    std::string bookIdExpectedMessage(std::string_view input) {
        return std::format("‚{}‘ ist eine Ausweis-Nr. {}", input, bookIdMissingMessage);
    }

    std::string memberIdExpectedMessage(std::string_view input) {
        return std::format("‚{}‘ ist eine Buch-ID. {}", input, memberIdMissingMessage);
    }

    std::string bookIdInvalidMessage(std::string_view input) {
        return std::format("‚{}‘ ist keine gültige Buch-ID. Bitte prüfen Sie die Eingabe, z. B. B-01042.", input);
    }

    std::string memberIdInvalidMessage(std::string_view input) {
        return std::format("‚{}‘ ist keine gültige Ausweis-Nr. Bitte prüfen Sie die Eingabe, z. B. A-0042.", input);
    }

    std::string bookNotFoundMessage(std::uint32_t bookId) {
        return std::format("Zur Buch-ID ‚{}‘ existiert kein Buch. Bitte die Eingabe prüfen.", formatBookId(bookId));
    }

    std::string memberNotFoundMessage(std::uint32_t memberId) {
        return std::format("Zur Ausweis-Nr. ‚{}‘ existiert keine ausleihende Person. Bitte die Eingabe prüfen.",
                           formatMemberId(memberId));
    }

    std::string bookAlreadyLentMessage(std::string_view title, std::uint32_t bookId, std::string_view memberName,
                                       std::uint32_t memberId, std::chrono::year_month_day lentSince) {
        return std::format("‚{}‘ ({}) ist bereits ausgeliehen: an {} ({}) seit {}.", title, formatBookId(bookId),
                           memberName, formatMemberId(memberId), formatDate(lentSince));
    }

    std::string bookNotLentMessage(std::string_view title) {
        return std::format("‚{}‘ ist nicht ausgeliehen und kann nicht zurückgegeben werden.", title);
    }

    std::string lentBookDeletionMessage(std::string_view title) {
        return std::format("‚{}‘ ist ausgeliehen und kann erst nach der Rückgabe gelöscht werden.", title);
    }

    std::string openLoansMessage(std::string_view memberName, std::uint32_t memberId, std::size_t lentBooks) {
        return std::format("{} ({}) hat noch {} {}. Bitte zuerst die Rückgabe buchen.", memberName,
                           formatMemberId(memberId), lentBooks,
                           lentBooks == 1 ? "ausgeliehenes Buch" : "ausgeliehene Bücher");
    }

    std::string storageErrorMessage(std::string_view fileName) {
        return std::format(
            "Die Änderung konnte nicht gespeichert werden ({}). "
            "Bitte prüfen Sie den Speicherplatz und versuchen Sie es erneut.",
            fileName);
    }

    std::string corruptFileMessage(std::string_view fileName) {
        return std::format(
            "Die Datei {} ist beschädigt oder hat ein unbekanntes Format. "
            "Das Programm wird beendet, die Datei bleibt unverändert.",
            fileName);
    }

    std::string unknownVersionMessage(std::string_view fileName, std::uint16_t version,
                                      std::uint16_t supportedVersion) {
        return std::format("{} Die Datei hat die Formatversion {}, unterstützt wird Version {}.",
                           corruptFileMessage(fileName), version, supportedVersion);
    }
}
