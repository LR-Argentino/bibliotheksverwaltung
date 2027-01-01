#ifndef BIBLIOTHEKSVERWALTUNG_STOREDLIST_HPP
#define BIBLIOTHEKSVERWALTUNG_STOREDLIST_HPP

#include <cstdint>
#include <vector>

#include "bib/Id.hpp"

namespace bib {
    // Inhalt eines Datenspeichers: die Datensätze und die nächste freie ID.
    template <typename T>
    struct StoredList {
        std::vector<T> items;
        std::uint32_t nextId = firstId;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_STOREDLIST_HPP
