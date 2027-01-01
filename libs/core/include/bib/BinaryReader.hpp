#ifndef BIBLIOTHEKSVERWALTUNG_BINARYREADER_HPP
#define BIBLIOTHEKSVERWALTUNG_BINARYREADER_HPP

#include <cstdint>
#include <optional>
#include <span>
#include <string>

namespace bib {
    // Liest Werte in der Reihenfolge, in der BinaryWriter sie geschrieben hat.
    // Reichen die restlichen Bytes nicht, ist das Ergebnis leer und es wird nichts verbraucht.
    // Der Reader kopiert die Bytes nicht, sie müssen länger leben als er.
    class BinaryReader {
    public:
        explicit BinaryReader(std::span<const std::uint8_t> bytes);

        std::optional<std::uint8_t> readU8();
        std::optional<std::uint16_t> readU16();
        std::optional<std::uint32_t> readU32();
        std::optional<std::int64_t> readI64();
        std::optional<std::string> readString();

        // true, wenn alle Bytes gelesen sind.
        bool atEnd() const;

    private:
        std::span<const std::uint8_t> remaining_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_BINARYREADER_HPP
