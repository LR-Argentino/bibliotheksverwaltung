#ifndef BIBLIOTHEKSVERWALTUNG_BOOKINPUT_HPP
#define BIBLIOTHEKSVERWALTUNG_BOOKINPUT_HPP

#include <string>

namespace bib {
    struct BookInput {
        std::string isbn;
        std::string title;
        std::string author;
        std::string year;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_BOOKINPUT_HPP
