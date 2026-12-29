#include "bib/Member.hpp"

#include <utility>

namespace bib {
    Member::Member(uint32_t id, std::string firstName, std::string lastName, std::string email)
        : id_(id),
          firstName_(std::move(firstName)),
          lastName_(std::move(lastName)),
          email_(std::move(email)) {}

    uint32_t Member::id() const { return id_; }
    const std::string& Member::firstName() const { return firstName_; }
    const std::string& Member::lastName() const { return lastName_; }
    const std::string& Member::email() const { return email_; }
}
