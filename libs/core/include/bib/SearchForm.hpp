//
// Created by Luca Argentino on 29.12.2026.
//

#ifndef BIBLIOTHEKSVERWALTUNG_SEARCHFORM_HPP
#define BIBLIOTHEKSVERWALTUNG_SEARCHFORM_HPP

#include <string>
#include <string_view>

namespace bib {
    // Trennt die Teile eines Suchschlüssels, damit die Suche nichts über Feldgrenzen hinweg findet.
    inline constexpr char searchKeySeparator = '\n';

    std::string toSearchForm(std::string_view text);
}

#endif //BIBLIOTHEKSVERWALTUNG_SEARCHFORM_HPP