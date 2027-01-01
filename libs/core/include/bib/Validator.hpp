#ifndef BIBLIOTHEKSVERWALTUNG_VALIDATOR_HPP
#define BIBLIOTHEKSVERWALTUNG_VALIDATOR_HPP

#include <chrono>
#include <string>
#include <string_view>

#include "bib/BookInput.hpp"
#include "bib/Clock.hpp"
#include "bib/MemberInput.hpp"
#include "bib/Result.hpp"

namespace bib {
    class Validator {
    public:
        explicit Validator(Clock clock);

        // Bereinigen und prüfen alle Felder. Der Wert ist die bereinigte Eingabe.
        Result<BookInput> validateBook(const BookInput& input) const;
        Result<MemberInput> validateMember(const MemberInput& input) const;

        // Lehnt Tage ab, die es im Kalender nicht gibt, z. B. den 30.02.2026.
        static Result<std::chrono::year_month_day> validateDate(std::chrono::year_month_day date);

        // Der Wert ist der bereinigte Suchbegriff. Ein leerer Suchbegriff ist gültig.
        static Result<std::string> validateSearchTerm(std::string_view query);

        // Erwartet eine mit cleanIsbn bereinigte ISBN: ohne Bindestriche, mit großem "X".
        static bool isValidIsbn(std::string_view isbn);

        // Erwartet eine mit cleanText bereinigte E-Mail.
        static bool isValidEmail(std::string_view email);

    private:
        Clock clock_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_VALIDATOR_HPP
