#ifndef BIBLIOTHEKSVERWALTUNG_MEMBERINPUT_HPP
#define BIBLIOTHEKSVERWALTUNG_MEMBERINPUT_HPP

#include <string>

namespace bib {
    struct MemberInput {
        std::string firstName;
        std::string lastName;
        std::string email;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_MEMBERINPUT_HPP
