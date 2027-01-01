#include "bib/Validator.hpp"

#include <algorithm>
#include <charconv>
#include <cstddef>
#include <optional>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

#include "bib/ErrorCode.hpp"
#include "bib/FieldError.hpp"
#include "bib/InputCleaning.hpp"
#include "bib/LocalTime.hpp"
#include "bib/Messages.hpp"

namespace bib {
    namespace {
        constexpr std::size_t isbn10Length = 10;
        constexpr std::size_t isbn13Length = 13;
        constexpr std::size_t maxEmailLength = 254;
        constexpr std::size_t maxTitleLength = 200;
        constexpr std::size_t maxAuthorLength = 100;
        constexpr std::size_t maxNameLength = 100;
        constexpr std::size_t maxSearchTermLength = 100;
        constexpr int minYear = 1450;

        // In UTF-8 beginnt jedes Folgebyte eines Zeichens mit den Bits 10.
        constexpr unsigned char leadingBitsMask = 0b1100'0000;
        constexpr unsigned char continuationBits = 0b1000'0000;

        bool startsCharacter(char character) {
            const auto byte = static_cast<unsigned char>(character);
            return (byte & leadingBitsMask) != continuationBits;
        }

        // Zählt Unicode-Zeichen (Codepoints), nicht Bytes.
        std::size_t countCharacters(std::string_view text) {
            return static_cast<std::size_t>(std::count_if(text.begin(), text.end(), startsCharacter));
        }

        bool contains(std::string_view text, char character) {
            return text.find(character) != std::string_view::npos;
        }

        bool isDigit(char character) {
            return character >= '0' && character <= '9';
        }

        bool containsOnlyDigits(std::string_view text) {
            return std::all_of(text.begin(), text.end(), isDigit);
        }

        int digitValue(char digit) {
            return digit - '0';
        }

        bool isValidIsbn10(std::string_view isbn) {
            const char checkDigit = isbn.back();
            const std::string_view digits = isbn.substr(0, isbn.size() - 1);
            if (!containsOnlyDigits(digits) || !(isDigit(checkDigit) || checkDigit == 'X')) {
                return false;
            }

            // Gewichte 10, 9, ..., 2 und für die Prüfziffer 1.
            int sum = checkDigit == 'X' ? 10 : digitValue(checkDigit);
            int weight = 10;
            for (const char digit : digits) {
                sum += weight * digitValue(digit);
                --weight;
            }
            return sum % 11 == 0;
        }

        bool isValidIsbn13(std::string_view isbn) {
            if (!containsOnlyDigits(isbn)) {
                return false;
            }

            // Gewichte abwechselnd 1 und 3, die Prüfziffer hat das Gewicht 1.
            int sum = 0;
            int weight = 1;
            for (const char digit : isbn) {
                sum += weight * digitValue(digit);
                weight = weight == 1 ? 3 : 1;
            }
            return sum % 10 == 0;
        }

        std::optional<int> parseYear(std::string_view text) {
            int year = 0;
            const char* const end = text.data() + text.size();
            const auto [rest, error] = std::from_chars(text.data(), end, year);
            if (error != std::errc{} || rest != end) {
                return std::nullopt;
            }
            return year;
        }

        // Die folgenden Funktionen liefern die Meldung zum Feld oder nullopt, wenn es gültig ist.
        using FieldMessage = std::optional<std::string>;

        FieldMessage checkRequiredText(std::string_view text, std::size_t maxLength,
                                       std::string_view missingMessage, std::string_view tooLongMessage) {
            if (text.empty()) {
                return std::string(missingMessage);
            }
            if (countCharacters(text) > maxLength) {
                return std::string(tooLongMessage);
            }
            return std::nullopt;
        }

        // "X" ist nur am Ende erlaubt und nie bei einer ISBN-13.
        bool hasOnlyIsbnCharacters(std::string_view isbn) {
            const char last = isbn.back();
            const bool endsWithAllowedX = last == 'X' && isbn.size() != isbn13Length;
            return containsOnlyDigits(isbn.substr(0, isbn.size() - 1)) && (isDigit(last) || endsWithAllowedX);
        }

        FieldMessage checkIsbn(std::string_view isbn) {
            if (isbn.empty()) {
                return std::string(isbnMissingMessage);
            }
            if (!hasOnlyIsbnCharacters(isbn)) {
                return std::string(isbnCharactersMessage);
            }
            if (isbn.size() != isbn10Length && isbn.size() != isbn13Length) {
                return std::string(isbnLengthMessage);
            }
            if (!Validator::isValidIsbn(isbn)) {
                return std::string(isbnCheckDigitMessage);
            }
            return std::nullopt;
        }

        FieldMessage checkYear(std::string_view text, int currentYear) {
            if (text.empty()) {
                return std::string(yearMissingMessage);
            }
            const std::optional<int> year = parseYear(text);
            if (!year || *year < minYear || *year > currentYear) {
                return yearRangeMessage(minYear, currentYear);
            }
            return std::nullopt;
        }

        FieldMessage checkEmail(std::string_view email) {
            const FieldMessage lengthMessage =
                checkRequiredText(email, maxEmailLength, emailMissingMessage, emailTooLongMessage);
            if (lengthMessage) {
                return lengthMessage;
            }
            if (!Validator::isValidEmail(email)) {
                return std::string(emailInvalidMessage);
            }
            return std::nullopt;
        }

        void addError(std::vector<FieldError>& errors, std::string field, FieldMessage message) {
            if (message) {
                errors.push_back({.field = std::move(field), .message = std::move(*message)});
            }
        }
    }

    Validator::Validator(Clock clock) : clock_(std::move(clock)) {}

    Result<BookInput> Validator::validateBook(const BookInput& input) const {
        BookInput cleaned{
            .isbn = cleanIsbn(input.isbn),
            .title = cleanText(input.title),
            .author = cleanText(input.author),
            .year = cleanText(input.year),
        };

        std::vector<FieldError> errors;
        addError(errors, "title",
                 checkRequiredText(cleaned.title, maxTitleLength, titleMissingMessage, titleTooLongMessage));
        addError(errors, "author",
                 checkRequiredText(cleaned.author, maxAuthorLength, authorMissingMessage, authorTooLongMessage));
        addError(errors, "isbn", checkIsbn(cleaned.isbn));
        addError(errors, "year", checkYear(cleaned.year, static_cast<int>(localDate(clock_()).year())));

        if (!errors.empty()) {
            return Result<BookInput>::failure(ErrorCode::InvalidInput, "", std::move(errors));
        }
        return Result<BookInput>::success(std::move(cleaned));
    }

    Result<MemberInput> Validator::validateMember(const MemberInput& input) const {
        MemberInput cleaned{
            .firstName = cleanText(input.firstName),
            .lastName = cleanText(input.lastName),
            .email = cleanText(input.email),
        };

        std::vector<FieldError> errors;
        addError(errors, "firstName",
                 checkRequiredText(cleaned.firstName, maxNameLength, firstNameMissingMessage, firstNameTooLongMessage));
        addError(errors, "lastName",
                 checkRequiredText(cleaned.lastName, maxNameLength, lastNameMissingMessage, lastNameTooLongMessage));
        addError(errors, "email", checkEmail(cleaned.email));

        if (!errors.empty()) {
            return Result<MemberInput>::failure(ErrorCode::InvalidInput, "", std::move(errors));
        }
        return Result<MemberInput>::success(std::move(cleaned));
    }

    Result<std::chrono::year_month_day> Validator::validateDate(std::chrono::year_month_day date) {
        if (!date.ok()) {
            return Result<std::chrono::year_month_day>::failure(
                ErrorCode::InvalidInput, "", {{.field = "date", .message = std::string(invalidDateMessage)}});
        }
        return Result<std::chrono::year_month_day>::success(date);
    }

    Result<std::string> Validator::validateSearchTerm(std::string_view query) {
        std::string cleaned = cleanText(query);
        if (countCharacters(cleaned) > maxSearchTermLength) {
            return Result<std::string>::failure(
                ErrorCode::InvalidInput, "", {{.field = "query", .message = std::string(searchTermTooLongMessage)}});
        }
        return Result<std::string>::success(std::move(cleaned));
    }

    bool Validator::isValidIsbn(std::string_view isbn) {
        if (isbn.size() == isbn10Length) {
            return isValidIsbn10(isbn);
        }
        if (isbn.size() == isbn13Length) {
            return isValidIsbn13(isbn);
        }
        return false;
    }

    bool Validator::isValidEmail(std::string_view email) {
        if (countCharacters(email) > maxEmailLength || contains(email, ' ')) {
            return false;
        }

        const auto at = email.find('@');
        if (at == std::string_view::npos) {
            return false;
        }

        const std::string_view localPart = email.substr(0, at);
        const std::string_view domain = email.substr(at + 1);
        return !localPart.empty() && !contains(domain, '@') && contains(domain, '.');
    }
}
