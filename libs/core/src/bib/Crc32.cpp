#include "bib/Crc32.hpp"

namespace bib {
    namespace {
        constexpr int bitsPerByte = 8;
        constexpr std::uint32_t polynomial = 0xEDB88320;
        constexpr std::uint32_t allBitsSet = 0xFFFFFFFF;
    }

    std::uint32_t crc32(std::span<const std::uint8_t> bytes) {
        std::uint32_t remainder = allBitsSet;

        for (const std::uint8_t byte : bytes) {
            remainder ^= byte;
            for (int bit = 0; bit < bitsPerByte; ++bit) {
                const bool lastBitSet = (remainder & 1) != 0;
                remainder >>= 1;
                if (lastBitSet) {
                    remainder ^= polynomial;
                }
            }
        }

        return remainder ^ allBitsSet;
    }
}
