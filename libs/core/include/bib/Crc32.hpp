#ifndef BIBLIOTHEKSVERWALTUNG_CRC32_HPP
#define BIBLIOTHEKSVERWALTUNG_CRC32_HPP

#include <cstdint>
#include <span>

namespace bib {
    // Berechnet die CRC32-Prüfsumme, mit der beschädigte Dateien erkannt werden.
    std::uint32_t crc32(std::span<const std::uint8_t> bytes);
}

#endif //BIBLIOTHEKSVERWALTUNG_CRC32_HPP
