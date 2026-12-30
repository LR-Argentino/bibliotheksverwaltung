#include "bib/IdFormat.hpp"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <format>
#include <system_error>

#include "bib/ErrorCode.hpp"
#include "bib/Id.hpp"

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

        Result<std::uint32_t> parseId(std::string_view text, std::string_view prefix) {
            if (hasPrefix(text, prefix)) {
                text.remove_prefix(prefix.size());
            }

            std::uint32_t id = noId;
            const char* const end = text.data() + text.size();
            const auto [rest, error] = std::from_chars(text.data(), end, id);

            // Ein falsches Präfix bleibt im Text stehen und scheitert hier, weil es keine Ziffer ist.
            if (error != std::errc{} || rest != end || id == noId) {
                // TODO: Meldungstext ergänzen (Task 4.14).
                return Result<std::uint32_t>::failure(ErrorCode::InvalidInput, "");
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
        return parseId(text, bookPrefix);
    }

    Result<std::uint32_t> parseMemberId(std::string_view text) {
        return parseId(text, memberPrefix);
    }
}
