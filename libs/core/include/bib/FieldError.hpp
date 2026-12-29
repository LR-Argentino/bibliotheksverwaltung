#ifndef BIBLIOTHEKSVERWALTUNG_FIELDERROR_HPP
#define BIBLIOTHEKSVERWALTUNG_FIELDERROR_HPP

#include <string>

namespace bib {
    struct FieldError {
        std::string field;
        std::string message;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_FIELDERROR_HPP
