#ifndef BIBLIOTHEKSVERWALTUNG_FIELDLIMITS_HPP
#define BIBLIOTHEKSVERWALTUNG_FIELDLIMITS_HPP

#include <cstddef>

// Grenzen der Eingabefelder aus der Spec "input-validation". Der Validator prüft sie,
// die Oberfläche stellt ihre Felder danach ein. Längen zählen Unicode-Zeichen.
namespace bib {
    inline constexpr std::size_t maxTitleLength = 200;
    inline constexpr std::size_t maxAuthorLength = 100;
    inline constexpr std::size_t maxNameLength = 100;
    inline constexpr std::size_t maxEmailLength = 254;
    inline constexpr std::size_t maxSearchTermLength = 100;
    inline constexpr int minYear = 1450;
}

#endif //BIBLIOTHEKSVERWALTUNG_FIELDLIMITS_HPP
