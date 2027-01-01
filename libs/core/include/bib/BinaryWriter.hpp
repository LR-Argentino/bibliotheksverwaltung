#ifndef BIBLIOTHEKSVERWALTUNG_BINARYWRITER_HPP
#define BIBLIOTHEKSVERWALTUNG_BINARYWRITER_HPP

#include <cstdint>
#include <string_view>
#include <vector>

namespace bib {
    // Hängt Werte als Bytes hintereinander: feste Breite, Little-Endian.
    class BinaryWriter {
    public:
        void writeU8(std::uint8_t value);
        void writeU16(std::uint16_t value);
        void writeU32(std::uint32_t value);
        void writeI64(std::int64_t value);

        // Schreibt die Länge in Byte als U32, danach die Bytes des Textes ohne Nullterminator.
        void writeString(std::string_view text);

        const std::vector<std::uint8_t>& bytes() const;

    private:
        std::vector<std::uint8_t> bytes_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_BINARYWRITER_HPP
