#include "bib/Messages.hpp"

#include <format>

namespace bib {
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
