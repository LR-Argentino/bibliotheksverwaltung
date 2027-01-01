#ifndef BIBLIOTHEKSVERWALTUNG_FILEHEADER_HPP
#define BIBLIOTHEKSVERWALTUNG_FILEHEADER_HPP

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

#include "bib/BinaryReader.hpp"
#include "bib/BinaryWriter.hpp"
#include "bib/Id.hpp"

namespace bib {
    // Die ersten 4 Byte einer Datei, sie zeigen ihren Inhalt an.
    using FileSignature = std::array<char, 4>;

    inline constexpr FileSignature bookSignature{'B', 'I', 'B', 'B'};
    inline constexpr FileSignature memberSignature{'B', 'I', 'B', 'M'};
    inline constexpr FileSignature transactionSignature{'B', 'I', 'B', 'T'};

    inline constexpr std::uint16_t formatVersion = 1;

    struct FileHeader {
        FileSignature signature{};
        std::uint16_t version = formatVersion;
        std::uint32_t nextId = firstId;
        std::uint32_t count = 0;
    };

    // Kennung, Version, nächste freie ID und Anzahl.
    inline constexpr std::size_t fileHeaderSize = 4 + 2 + 4 + 4;

    void writeHeader(BinaryWriter& writer, const FileHeader& header);

    // Prüft nur, ob genug Bytes da sind, nicht ob Kennung und Version stimmen.
    std::optional<FileHeader> readHeader(BinaryReader& reader);
}

#endif //BIBLIOTHEKSVERWALTUNG_FILEHEADER_HPP
