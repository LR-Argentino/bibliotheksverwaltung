#include "bib/Member.hpp"

#include <utility>

#include "bib/SearchForm.hpp"

namespace bib {
    namespace {
        std::string makeSearchKey(const std::string& firstName, const std::string& lastName, const std::string& email) {
            // Leerzeichen zwischen Vor- und Nachname, damit die Suche auch den vollen Namen findet.
            return toSearchForm(firstName) + ' ' + toSearchForm(lastName) + searchKeySeparator + toSearchForm(email);
        }
    }

    Member::Member(uint32_t id, std::string firstName, std::string lastName, std::string email)
        : id_(id),
          firstName_(std::move(firstName)),
          lastName_(std::move(lastName)),
          email_(std::move(email)),
          searchKey_(makeSearchKey(firstName_, lastName_, email_)) {}

    uint32_t Member::id() const { return id_; }
    const std::string& Member::firstName() const { return firstName_; }
    const std::string& Member::lastName() const { return lastName_; }
    const std::string& Member::email() const { return email_; }
    const std::string& Member::searchKey() const { return searchKey_; }

    void Member::edit(std::string firstName, std::string lastName, std::string email) {
        // Zuerst erzeugen: Scheitert das, ist die Person noch unverändert.
        std::string searchKey = makeSearchKey(firstName, lastName, email);

        firstName_ = std::move(firstName);
        lastName_ = std::move(lastName);
        email_ = std::move(email);
        searchKey_ = std::move(searchKey);
    }
}
