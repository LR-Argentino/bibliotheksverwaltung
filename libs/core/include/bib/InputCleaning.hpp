#ifndef BIBLIOTHEKSVERWALTUNG_INPUTCLEANING_HPP
#define BIBLIOTHEKSVERWALTUNG_INPUTCLEANING_HPP

#include <string>
#include <string_view>

namespace bib {
    // Entfernt alle Steuerzeichen und die Leerzeichen am Anfang und Ende.
    std::string cleanText(std::string_view text);

    // Wie cleanText, entfernt zusätzlich alle Bindestriche und macht aus "x" ein "X".
    std::string cleanIsbn(std::string_view text);
}

#endif //BIBLIOTHEKSVERWALTUNG_INPUTCLEANING_HPP
