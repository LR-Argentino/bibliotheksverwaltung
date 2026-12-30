#include "bib/InputCleaning.hpp"

#include <algorithm>

namespace bib {
    namespace {
        // ASCII-Steuerzeichen sind alle Codes vor dem Leerzeichen und zusätzlich DEL.
        constexpr unsigned char firstNonControlCode = 0x20;
        constexpr unsigned char deleteCode = 0x7F;

        // Nicht std::iscntrl: Das hängt von der Locale ab und kann Bytes von Umlauten treffen.
        bool isControlCharacter(char character) {
            const auto byte = static_cast<unsigned char>(character);
            return byte < firstNonControlCode || byte == deleteCode;
        }
    }

    std::string cleanText(std::string_view text) {
        std::string cleaned(text);

        // Steuerzeichen zuerst, sonst blieben Leerzeichen übrig, die sie am Rand verdecken.
        std::erase_if(cleaned, isControlCharacter);

        const auto first = cleaned.find_first_not_of(' ');
        if (first == std::string::npos) {
            return "";
        }

        const auto last = cleaned.find_last_not_of(' ');
        return cleaned.substr(first, last - first + 1);
    }

    std::string cleanIsbn(std::string_view text) {
        std::string cleaned = cleanText(text);
        std::erase(cleaned, '-');
        std::replace(cleaned.begin(), cleaned.end(), 'x', 'X');
        return cleaned;
    }
}
