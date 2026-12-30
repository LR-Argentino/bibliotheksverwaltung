#include "bib/IdFormat.hpp"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <format>
#include <system_error>
#include <utility>

#include "bib/ErrorCode.hpp"
#include "bib/Id.hpp"
#include "bib/InputCleaning.hpp"
#include "bib/Messages.hpp"

namespace bib {
    namespace {
        constexpr std::string_view bookPrefix = "B-";
        constexpr std::string_view memberPrefix = "A-";
        constexpr int bookIdMinDigits = 5;
        constexpr int memberIdMinDigits = 4;

        bool equalsIgnoringCase(char expectedUpper, char actual) {
            return std::toupper(static_cast<unsigned char>(actual)) == expectedUpper;
        }

        bool hasPrefix(std::string_view text, std::string_view prefix) {
            return text.size() >= prefix.size()
                && std::equal(prefix.begin(), prefix.end(), text.begin(), equalsIgnoringCase);
        }

        // Alles, worin sich das Einlesen von Buch-ID und Ausweis-Nr. unterscheidet.
        struct IdRules {
            std::string_view prefix;
            std::string_view otherPrefix;
            std::string_view missingMessage;
            std::string (*wrongPrefixMessage)(std::string_view input);
            std::string (*invalidMessage)(std::string_view input);
        };

        constexpr IdRules bookIdRules{
            .prefix = bookPrefix,
            .otherPrefix = memberPrefix,
            .missingMessage = bookIdMissingMessage,
            .wrongPrefixMessage = bookIdExpectedMessage,
            .invalidMessage = bookIdInvalidMessage,
        };

        constexpr IdRules memberIdRules{
            .prefix = memberPrefix,
            .otherPrefix = bookPrefix,
            .missingMessage = memberIdMissingMessage,
            .wrongPrefixMessage = memberIdExpectedMessage,
            .invalidMessage = memberIdInvalidMessage,
        };

        Result<std::uint32_t> invalidInput(std::string message) {
            return Result<std::uint32_t>::failure(ErrorCode::InvalidInput, std::move(message));
        }

        Result<std::uint32_t> parseId(std::string_view text, const IdRules& rules) {
            const std::string input = cleanText(text);
            if (input.empty()) {
                return invalidInput(std::string(rules.missingMessage));
            }
            if (hasPrefix(input, rules.otherPrefix)) {
                return invalidInput(rules.wrongPrefixMessage(input));
            }

            std::string_view digits = input;
            if (hasPrefix(digits, rules.prefix)) {
                digits.remove_prefix(rules.prefix.size());
            }

            std::uint32_t id = noId;
            const char* const end = digits.data() + digits.size();
            const auto [rest, error] = std::from_chars(digits.data(), end, id);
            if (error != std::errc{} || rest != end || id == noId) {
                return invalidInput(rules.invalidMessage(input));
            }

            return Result<std::uint32_t>::success(id);
        }
    }

    std::string formatBookId(std::uint32_t id) {
        return std::format("{}{:0{}}", bookPrefix, id, bookIdMinDigits);
    }

    std::string formatMemberId(std::uint32_t id) {
        return std::format("{}{:0{}}", memberPrefix, id, memberIdMinDigits);
    }

    Result<std::uint32_t> parseBookId(std::string_view text) {
        return parseId(text, bookIdRules);
    }

    Result<std::uint32_t> parseMemberId(std::string_view text) {
        return parseId(text, memberIdRules);
    }
}
