#include "bib/FileHeader.hpp"

namespace bib {
    void writeHeader(BinaryWriter& writer, const FileHeader& header) {
        for (const char character : header.signature) {
            writer.writeU8(static_cast<std::uint8_t>(character));
        }
        writer.writeU16(header.version);
        writer.writeU32(header.nextId);
        writer.writeU32(header.count);
    }

    std::optional<FileHeader> readHeader(BinaryReader& reader) {
        FileHeader header;
        for (char& character : header.signature) {
            const auto byte = reader.readU8();
            if (!byte) {
                return std::nullopt;
            }
            character = static_cast<char>(*byte);
        }

        const auto version = reader.readU16();
        const auto nextId = reader.readU32();
        const auto count = reader.readU32();
        if (!version || !nextId || !count) {
            return std::nullopt;
        }
        header.version = *version;
        header.nextId = *nextId;
        header.count = *count;

        return header;
    }
}
