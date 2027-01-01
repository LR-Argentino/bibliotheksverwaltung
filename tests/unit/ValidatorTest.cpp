#include <gtest/gtest.h>

#include <chrono>
#include <cstddef>
#include <string>
#include <vector>

#include "TestTime.hpp"
#include "bib/BookInput.hpp"
#include "bib/ErrorCode.hpp"
#include "bib/InputCleaning.hpp"
#include "bib/MemberInput.hpp"
#include "bib/Result.hpp"
#include "bib/Validator.hpp"

namespace {
    using bib::test::localTime;

    std::string repeat(const std::string& text, std::size_t count) {
        std::string result;
        for (std::size_t i = 0; i < count; ++i) {
            result += text;
        }
        return result;
    }

    bib::Validator validatorAt(std::chrono::sys_seconds now) {
        return bib::Validator([now] { return now; });
    }

    bib::Validator validatorIn2026() {
        return validatorAt(localTime(2026, 6, 15, 12, 0, 0));
    }

    bib::BookInput validBook() {
        return {
            .isbn = "9783161484100",
            .title = "Der Process",
            .author = "Franz Kafka",
            .year = "1925",
        };
    }

    bib::MemberInput validMember() {
        return {
            .firstName = "Erika",
            .lastName = "Mustermann",
            .email = "erika@beispiel.de",
        };
    }

    // Namen der fehlerhaften Felder, leer bei gültiger Eingabe.
    template <typename T>
    std::vector<std::string> fieldNames(const bib::Result<T>& result) {
        std::vector<std::string> fields;
        for (const auto& error : result.fieldErrors()) {
            fields.push_back(error.field);
        }
        return fields;
    }

    std::vector<std::string> invalidFields(const bib::Validator& validator, const bib::BookInput& input) {
        return fieldNames(validator.validateBook(input));
    }

    std::vector<std::string> invalidFields(const bib::MemberInput& input) {
        return fieldNames(validatorIn2026().validateMember(input));
    }

    using Fields = std::vector<std::string>;

    // Meldung des einzigen Feldfehlers. Bei null oder mehreren Fehlern ein Hinweistext.
    template <typename T>
    std::string onlyMessage(const bib::Result<T>& result) {
        return result.fieldErrors().size() == 1 ? result.fieldErrors().front().message
                                                : "nicht genau ein Feldfehler";
    }

    std::string messageFor(const bib::BookInput& input) {
        return onlyMessage(validatorIn2026().validateBook(input));
    }

    std::string messageFor(const bib::MemberInput& input) {
        return onlyMessage(validatorIn2026().validateMember(input));
    }
}

TEST(ValidatorIsbnTest, AcceptsValidIsbn13) {
    EXPECT_TRUE(bib::Validator::isValidIsbn("9783161484100"));
}

TEST(ValidatorIsbnTest, AcceptsValidIsbn10) {
    EXPECT_TRUE(bib::Validator::isValidIsbn("0306406152"));
}

TEST(ValidatorIsbnTest, AcceptsIsbn10WithXAsCheckDigit) {
    EXPECT_TRUE(bib::Validator::isValidIsbn("080442957X"));
}

TEST(ValidatorIsbnTest, AcceptsCleanedInput) {
    EXPECT_TRUE(bib::Validator::isValidIsbn(bib::cleanIsbn("978-3-16-148410-0")));
    EXPECT_TRUE(bib::Validator::isValidIsbn(bib::cleanIsbn("0-8044-2957-x")));
}

TEST(ValidatorIsbnTest, RejectsWrongCheckDigit) {
    EXPECT_FALSE(bib::Validator::isValidIsbn("9783161484101"));
    EXPECT_FALSE(bib::Validator::isValidIsbn("0306406153"));
    EXPECT_FALSE(bib::Validator::isValidIsbn("030640615X"));
}

TEST(ValidatorIsbnTest, RejectsSwappedDigits) {
    // Ohne Gewichte bliebe die Summe gleich und der Zahlendreher unbemerkt.
    EXPECT_FALSE(bib::Validator::isValidIsbn("9783164184100"));
    EXPECT_FALSE(bib::Validator::isValidIsbn("0360406152"));
}

TEST(ValidatorIsbnTest, RejectsWrongLength) {
    EXPECT_FALSE(bib::Validator::isValidIsbn(""));
    EXPECT_FALSE(bib::Validator::isValidIsbn("978316148410"));
    EXPECT_FALSE(bib::Validator::isValidIsbn("97831614841000"));
}

TEST(ValidatorIsbnTest, RejectsXInTheMiddle) {
    // Mit X = 10 wäre die Summe 9 * 10 + 1 * 9 = 99, also durch 11 teilbar.
    EXPECT_FALSE(bib::Validator::isValidIsbn("0X00000009"));
}

TEST(ValidatorIsbnTest, RejectsXInIsbn13) {
    // Mit X = 10 wäre die Summe 110, also durch 10 teilbar.
    EXPECT_FALSE(bib::Validator::isValidIsbn("978316148410X"));
}

TEST(ValidatorIsbnTest, RejectsOtherCharacters) {
    EXPECT_FALSE(bib::Validator::isValidIsbn("97831614841a0"));
    EXPECT_FALSE(bib::Validator::isValidIsbn("978 316148410"));
}

TEST(ValidatorEmailTest, AcceptsValidEmail) {
    EXPECT_TRUE(bib::Validator::isValidEmail("name@beispiel.de"));
    EXPECT_TRUE(bib::Validator::isValidEmail("vor.nachname@mail.beispiel.de"));
}

TEST(ValidatorEmailTest, RejectsMissingAt) {
    EXPECT_FALSE(bib::Validator::isValidEmail(""));
    EXPECT_FALSE(bib::Validator::isValidEmail("name.beispiel.de"));
}

TEST(ValidatorEmailTest, RejectsSecondAt) {
    EXPECT_FALSE(bib::Validator::isValidEmail("name@beispiel@x.de"));
}

TEST(ValidatorEmailTest, RejectsMissingTextAroundAt) {
    EXPECT_FALSE(bib::Validator::isValidEmail("@beispiel.de"));
    EXPECT_FALSE(bib::Validator::isValidEmail("name@"));
}

TEST(ValidatorEmailTest, RejectsMissingDotAfterAt) {
    EXPECT_FALSE(bib::Validator::isValidEmail("name@beispiel"));
    // Ein Punkt vor dem "@" genügt nicht.
    EXPECT_FALSE(bib::Validator::isValidEmail("vor.nachname@beispiel"));
}

TEST(ValidatorEmailTest, RejectsSpaces) {
    EXPECT_FALSE(bib::Validator::isValidEmail("name beispiel@x.de"));
    EXPECT_FALSE(bib::Validator::isValidEmail("name@bei spiel.de"));
}

TEST(ValidatorEmailTest, ChecksMaximumLength) {
    // "@beispiel.de" hat 12 Zeichen.
    EXPECT_TRUE(bib::Validator::isValidEmail(repeat("a", 242) + "@beispiel.de"));
    EXPECT_FALSE(bib::Validator::isValidEmail(repeat("a", 243) + "@beispiel.de"));
}

TEST(ValidatorEmailTest, CountsCharactersInsteadOfBytes) {
    // Jedes "ä" ist ein Zeichen, belegt aber zwei Bytes.
    EXPECT_TRUE(bib::Validator::isValidEmail(repeat("ä", 242) + "@beispiel.de"));
    EXPECT_FALSE(bib::Validator::isValidEmail(repeat("ä", 243) + "@beispiel.de"));
}

TEST(ValidatorBookTest, AcceptsValidBook) {
    const auto result = validatorIn2026().validateBook(validBook());

    EXPECT_TRUE(result.ok());
    EXPECT_TRUE(result.fieldErrors().empty());
}

TEST(ValidatorBookTest, ReturnsCleanedInput) {
    const auto result = validatorIn2026().validateBook({
        .isbn = " 0-8044-2957-x ",
        .title = "  Der Process\t",
        .author = " Franz Kafka ",
        .year = " 1925 ",
    });

    ASSERT_TRUE(result.value().has_value());
    EXPECT_EQ(result.value()->isbn, "080442957X");
    EXPECT_EQ(result.value()->title, "Der Process");
    EXPECT_EQ(result.value()->author, "Franz Kafka");
    EXPECT_EQ(result.value()->year, "1925");
}

TEST(ValidatorBookTest, ReportsInvalidInput) {
    auto input = validBook();
    input.title = "   ";
    const auto result = validatorIn2026().validateBook(input);

    EXPECT_EQ(result.code(), bib::ErrorCode::InvalidInput);
    EXPECT_FALSE(result.value().has_value());
}

TEST(ValidatorBookTest, ChecksTitle) {
    auto input = validBook();
    input.title = "";
    EXPECT_EQ(invalidFields(validatorIn2026(), input), Fields{"title"});
    input.title = repeat("a", 200);
    EXPECT_EQ(invalidFields(validatorIn2026(), input), Fields{});
    input.title = repeat("a", 201);
    EXPECT_EQ(invalidFields(validatorIn2026(), input), Fields{"title"});
}

TEST(ValidatorBookTest, CountsUmlautsInTitleAsOneCharacter) {
    auto input = validBook();
    input.title = repeat("Ä", 200);
    EXPECT_EQ(invalidFields(validatorIn2026(), input), Fields{});
    input.title = repeat("Ä", 201);
    EXPECT_EQ(invalidFields(validatorIn2026(), input), Fields{"title"});
}

TEST(ValidatorBookTest, ChecksAuthor) {
    auto input = validBook();
    input.author = "";
    EXPECT_EQ(invalidFields(validatorIn2026(), input), Fields{"author"});
    input.author = repeat("a", 100);
    EXPECT_EQ(invalidFields(validatorIn2026(), input), Fields{});
    input.author = repeat("a", 101);
    EXPECT_EQ(invalidFields(validatorIn2026(), input), Fields{"author"});
}

TEST(ValidatorBookTest, ChecksIsbn) {
    auto input = validBook();
    input.isbn = "9783161484101";
    EXPECT_EQ(invalidFields(validatorIn2026(), input), Fields{"isbn"});
}

TEST(ValidatorBookTest, ChecksYearRange) {
    auto input = validBook();
    input.year = "1449";
    EXPECT_EQ(invalidFields(validatorIn2026(), input), Fields{"year"});
    input.year = "1450";
    EXPECT_EQ(invalidFields(validatorIn2026(), input), Fields{});
    input.year = "2026";
    EXPECT_EQ(invalidFields(validatorIn2026(), input), Fields{});
    input.year = "2027";
    EXPECT_EQ(invalidFields(validatorIn2026(), input), Fields{"year"});
}

TEST(ValidatorBookTest, RejectsYearThatIsNoNumber) {
    auto input = validBook();
    for (const std::string year : {"", "19x5", "1925 n. Chr.", "-1925", "99999999999"}) {
        input.year = year;
        EXPECT_EQ(invalidFields(validatorIn2026(), input), Fields{"year"}) << year;
    }
}

TEST(ValidatorBookTest, ChangesYearAtLocalMidnight) {
    auto input = validBook();
    input.year = "2027";
    EXPECT_EQ(invalidFields(validatorAt(localTime(2026, 12, 31, 23, 59, 59)), input), Fields{"year"});
    EXPECT_EQ(invalidFields(validatorAt(localTime(2027, 1, 1, 0, 0, 0)), input), Fields{});
}

TEST(ValidatorMemberTest, AcceptsValidMember) {
    const auto result = validatorIn2026().validateMember(validMember());

    EXPECT_TRUE(result.ok());
    EXPECT_TRUE(result.fieldErrors().empty());
}

TEST(ValidatorMemberTest, ReturnsCleanedInput) {
    const auto result = validatorIn2026().validateMember({
        .firstName = " Hans-Peter ",
        .lastName = "\tMustermann",
        .email = " hans@beispiel.de\n",
    });

    ASSERT_TRUE(result.value().has_value());
    EXPECT_EQ(result.value()->firstName, "Hans-Peter");
    EXPECT_EQ(result.value()->lastName, "Mustermann");
    EXPECT_EQ(result.value()->email, "hans@beispiel.de");
}

TEST(ValidatorMemberTest, ReportsInvalidInput) {
    auto input = validMember();
    input.firstName = "   ";
    const auto result = validatorIn2026().validateMember(input);

    EXPECT_EQ(result.code(), bib::ErrorCode::InvalidInput);
    EXPECT_FALSE(result.value().has_value());
}

TEST(ValidatorMemberTest, ChecksFirstName) {
    auto input = validMember();
    input.firstName = "";
    EXPECT_EQ(invalidFields(input), Fields{"firstName"});
    input.firstName = repeat("ä", 100);
    EXPECT_EQ(invalidFields(input), Fields{});
    input.firstName = repeat("ä", 101);
    EXPECT_EQ(invalidFields(input), Fields{"firstName"});
}

TEST(ValidatorMemberTest, ChecksLastName) {
    auto input = validMember();
    input.lastName = "";
    EXPECT_EQ(invalidFields(input), Fields{"lastName"});
    input.lastName = repeat("ä", 100);
    EXPECT_EQ(invalidFields(input), Fields{});
    input.lastName = repeat("ä", 101);
    EXPECT_EQ(invalidFields(input), Fields{"lastName"});
}

TEST(ValidatorMemberTest, ChecksEmail) {
    auto input = validMember();
    input.email = "";
    EXPECT_EQ(invalidFields(input), Fields{"email"});
    input.email = "name@";
    EXPECT_EQ(invalidFields(input), Fields{"email"});
}

TEST(ValidatorBookTest, CollectsAllFieldErrors) {
    const bib::BookInput input{.isbn = "123", .title = " ", .author = "", .year = "1449"};
    const Fields expected{"title", "author", "isbn", "year"};
    EXPECT_EQ(invalidFields(validatorIn2026(), input), expected);
}

TEST(ValidatorMemberTest, CollectsAllFieldErrors) {
    const bib::MemberInput input{.firstName = " ", .lastName = "", .email = "name@"};
    const Fields expected{"firstName", "lastName", "email"};
    EXPECT_EQ(invalidFields(input), expected);
}

TEST(ValidatorMessageTest, ExplainsTitle) {
    auto input = validBook();
    input.title = "";
    EXPECT_EQ(messageFor(input), "Bitte geben Sie einen Titel ein.");
    input.title = repeat("a", 201);
    EXPECT_EQ(messageFor(input), "Der Titel darf höchstens 200 Zeichen haben.");
}

TEST(ValidatorMessageTest, ExplainsAuthor) {
    auto input = validBook();
    input.author = "";
    EXPECT_EQ(messageFor(input), "Bitte geben Sie einen Autor ein.");
    input.author = repeat("a", 101);
    EXPECT_EQ(messageFor(input), "Der Autor darf höchstens 100 Zeichen haben.");
}

TEST(ValidatorMessageTest, ExplainsIsbn) {
    auto input = validBook();
    input.isbn = "";
    EXPECT_EQ(messageFor(input), "Bitte geben Sie eine ISBN ein.");
    input.isbn = "978316148410";
    EXPECT_EQ(messageFor(input), "Die ISBN muss 10 oder 13 Ziffern haben.");
    input.isbn = "9783161484101";
    EXPECT_EQ(messageFor(input), "Diese ISBN ist ungültig. Bitte prüfen Sie die Eingabe.");
}

TEST(ValidatorMessageTest, ExplainsInvalidIsbnCharacters) {
    auto input = validBook();
    // Buchstabe, "X" in der Mitte, "X" am Ende einer ISBN-13.
    for (const std::string isbn : {"97831614841a0", "0X00000009", "978316148410X"}) {
        input.isbn = isbn;
        EXPECT_EQ(messageFor(input),
                  "Die ISBN darf nur Ziffern und Bindestriche enthalten, "
                  "ein ‚X‘ nur als letzte Stelle einer ISBN-10.") << isbn;
    }
}

TEST(ValidatorMessageTest, ExplainsYear) {
    auto input = validBook();
    input.year = "";
    EXPECT_EQ(messageFor(input), "Bitte geben Sie ein Erscheinungsjahr ein.");
    for (const std::string year : {"1449", "2027", "19x5"}) {
        input.year = year;
        EXPECT_EQ(messageFor(input), "Das Erscheinungsjahr muss zwischen 1450 und 2026 liegen.") << year;
    }
}

TEST(ValidatorMessageTest, ExplainsNames) {
    auto input = validMember();
    input.firstName = "";
    EXPECT_EQ(messageFor(input), "Bitte geben Sie einen Vornamen ein.");
    input.firstName = repeat("a", 101);
    EXPECT_EQ(messageFor(input), "Der Vorname darf höchstens 100 Zeichen haben.");

    input = validMember();
    input.lastName = "";
    EXPECT_EQ(messageFor(input), "Bitte geben Sie einen Nachnamen ein.");
    input.lastName = repeat("a", 101);
    EXPECT_EQ(messageFor(input), "Der Nachname darf höchstens 100 Zeichen haben.");
}

TEST(ValidatorMessageTest, ExplainsEmail) {
    auto input = validMember();
    input.email = "";
    EXPECT_EQ(messageFor(input), "Bitte geben Sie eine E-Mail-Adresse ein.");
    input.email = repeat("a", 243) + "@beispiel.de";
    EXPECT_EQ(messageFor(input), "Die E-Mail-Adresse darf höchstens 254 Zeichen haben.");
    input.email = "name@";
    EXPECT_EQ(messageFor(input), "Bitte geben Sie eine gültige E-Mail-Adresse ein, z. B. name@beispiel.de.");
}

TEST(ValidatorTest, AcceptsOnlyExistingDates) {
    using namespace std::chrono_literals;

    EXPECT_EQ(bib::Validator::validateDate(2026y / 2 / 28).value(), 2026y / 2 / 28);
    EXPECT_TRUE(bib::Validator::validateDate(2028y / 2 / 29).ok());
    for (const auto date : {2026y / 2 / 29, 2026y / 2 / 30, 2026y / 13 / 1, 2026y / 1 / 0}) {
        const auto result = bib::Validator::validateDate(date);

        EXPECT_EQ(result.code(), bib::ErrorCode::InvalidInput);
        ASSERT_EQ(result.fieldErrors().size(), 1u);
        EXPECT_EQ(result.fieldErrors()[0].field, "date");
        EXPECT_EQ(result.fieldErrors()[0].message, "Bitte geben Sie ein gültiges Datum ein.");
    }
}

TEST(ValidatorTest, AcceptsSearchTermUpTo100Characters) {
    EXPECT_EQ(bib::Validator::validateSearchTerm("").value(), "");
    EXPECT_EQ(bib::Validator::validateSearchTerm(" Momo ").value(), "Momo");
    // Umlaute belegen zwei Bytes, zählen aber als ein Zeichen.
    EXPECT_TRUE(bib::Validator::validateSearchTerm(repeat("ä", 100)).ok());

    const auto result = bib::Validator::validateSearchTerm(repeat("ä", 101));

    EXPECT_EQ(result.code(), bib::ErrorCode::InvalidInput);
    ASSERT_EQ(result.fieldErrors().size(), 1u);
    EXPECT_EQ(result.fieldErrors()[0].field, "query");
    EXPECT_EQ(result.fieldErrors()[0].message, "Der Suchbegriff darf höchstens 100 Zeichen haben.");
}
