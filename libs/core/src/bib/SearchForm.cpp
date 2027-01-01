//
// Created by Luca Argentino on 29.12.2026.
//

#include "bib/SearchForm.hpp"

#include <cstddef>
#include <memory>

#include <utf8proc.h>

namespace bib {
    namespace {
        struct Utf8procDeleter {
            void operator()(utf8proc_uint8_t* memory) const {
                utf8proc_free(memory);
            }
        };
    }

    std::string toSearchForm(std::string_view text) {
        utf8proc_uint8_t* output = nullptr;
        const auto length = utf8proc_map(
            reinterpret_cast<const utf8proc_uint8_t*>(text.data()),
            static_cast<utf8proc_ssize_t>(text.size()),
            &output,
            UTF8PROC_CASEFOLD | UTF8PROC_COMPOSE | UTF8PROC_STABLE);
        const std::unique_ptr<utf8proc_uint8_t, Utf8procDeleter> owner(output);

        // Eine negative Länge ist ein Fehlercode, z. B. bei ungültigem UTF-8.
        if (length < 0) {
            return std::string(text);
        }

        return std::string(reinterpret_cast<const char*>(owner.get()), static_cast<std::size_t>(length));
    }
}
