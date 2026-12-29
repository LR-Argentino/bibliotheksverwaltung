//
// Created by Luca Argentino on 28.12.2026.
//

#include "bib/Book.hpp"

#include <utility>

namespace bib {
    Book::Book(uint32_t id, std::string isbn, std::string title, std::string author, uint16_t year)
        : id_(id),
          isbn_(std::move(isbn)),
          title_(std::move(title)),
          author_(std::move(author)),
          year_(year) {}

    uint32_t Book::id() const { return id_; }
    const std::string& Book::isbn() const { return isbn_; }
    const std::string& Book::title() const { return title_; }
    const std::string& Book::author() const { return author_; }
    uint16_t Book::year() const { return year_; }
    BookStatus Book::status() const { return isAvailable() ? BookStatus::Available : BookStatus::Lent; }
    uint32_t Book::borrowerId() const { return borrowerId_; }

    bool Book::isAvailable() const { return borrowerId_ == 0; }

    void Book::lendTo(uint32_t memberId) {
        borrowerId_ = memberId;
    }

    void Book::markReturned() {
        borrowerId_ = 0;
    }
}
