#ifndef BIBLIOTHEKSVERWALTUNG_IDFORMAT_HPP
#define BIBLIOTHEKSVERWALTUNG_IDFORMAT_HPP

#include <cstdint>
#include <string>
#include <string_view>

#include "bib/Result.hpp"

namespace bib {
    std::string formatBookId(std::uint32_t id);
    std::string formatMemberId(std::uint32_t id);

    Result<std::uint32_t> parseBookId(std::string_view text);
    Result<std::uint32_t> parseMemberId(std::string_view text);
}

#endif //BIBLIOTHEKSVERWALTUNG_IDFORMAT_HPP
