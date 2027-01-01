#include "bib/BinaryWriter.hpp"

#include <cstddef>

namespace bib {
    namespace {
        constexpr std::size_t bitsPerByte = 8;

        // Hängt die unteren byteCount Bytes von value an, das niederwertigste zuerst.
        void appendLittleEndian(std::vector<std::uint8_t>& bytes, std::uint64_t value, std::size_t byteCount) {
            for (std::size_t i = 0; i < byteCount; ++i) {
                bytes.push_back(static_cast<std::uint8_t>(value >> (bitsPerByte * i)));
            }
        }
    }

    void BinaryWriter::writeU8(std::uint8_t value) {
        appendLittleEndian(bytes_, value, sizeof(value));
    }

    void BinaryWriter::writeU16(std::uint16_t value) {
        appendLittleEndian(bytes_, value, sizeof(value));
    }

    void BinaryWriter::writeU32(std::uint32_t value) {
        appendLittleEndian(bytes_, value, sizeof(value));
    }

    void BinaryWriter::writeI64(std::int64_t value) {
        appendLittleEndian(bytes_, static_cast<std::uint64_t>(value), sizeof(value));
    }

    void BinaryWriter::writeString(std::string_view text) {
        writeU32(static_cast<std::uint32_t>(text.size()));
        for (const char character : text) {
            bytes_.push_back(static_cast<std::uint8_t>(character));
        }
    }

    const std::vector<std::uint8_t>& BinaryWriter::bytes() const {
        return bytes_;
    }
}
