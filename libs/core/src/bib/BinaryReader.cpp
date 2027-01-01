#include "bib/BinaryReader.hpp"

#include <cstddef>

namespace bib {
    namespace {
        constexpr std::size_t bitsPerByte = 8;

        // Liest eine Zahl vom Typ T und verkürzt remaining um die gelesenen Bytes.
        template<typename T>
        std::optional<T> takeLittleEndian(std::span<const std::uint8_t>& remaining) {
            if (remaining.size() < sizeof(T)) {
                return std::nullopt;
            }

            std::uint64_t value = 0;
            for (std::size_t i = 0; i < sizeof(T); ++i) {
                value |= std::uint64_t{remaining[i]} << (bitsPerByte * i);
            }
            remaining = remaining.subspan(sizeof(T));

            return static_cast<T>(value);
        }
    }

    BinaryReader::BinaryReader(std::span<const std::uint8_t> bytes) : remaining_(bytes) {}

    std::optional<std::uint8_t> BinaryReader::readU8() {
        return takeLittleEndian<std::uint8_t>(remaining_);
    }

    std::optional<std::uint16_t> BinaryReader::readU16() {
        return takeLittleEndian<std::uint16_t>(remaining_);
    }

    std::optional<std::uint32_t> BinaryReader::readU32() {
        return takeLittleEndian<std::uint32_t>(remaining_);
    }

    std::optional<std::int64_t> BinaryReader::readI64() {
        return takeLittleEndian<std::int64_t>(remaining_);
    }

    std::optional<std::string> BinaryReader::readString() {
        // Erst auf einer Kopie lesen, damit bei einem Fehler nichts verbraucht ist.
        auto rest = remaining_;
        const auto length = takeLittleEndian<std::uint32_t>(rest);
        if (!length || rest.size() < *length) {
            return std::nullopt;
        }

        const auto textBytes = rest.first(*length);
        remaining_ = rest.subspan(*length);

        return std::string(textBytes.begin(), textBytes.end());
    }

    bool BinaryReader::atEnd() const {
        return remaining_.empty();
    }
}
