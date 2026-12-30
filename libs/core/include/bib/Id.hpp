#ifndef BIBLIOTHEKSVERWALTUNG_ID_HPP
#define BIBLIOTHEKSVERWALTUNG_ID_HPP

#include <cstdint>

namespace bib {
    // IDs beginnen bei 1, die 0 steht für "keine ID", z. B. bei einem nicht ausgeliehenen Buch.
    inline constexpr std::uint32_t noId = 0;
}

#endif //BIBLIOTHEKSVERWALTUNG_ID_HPP
