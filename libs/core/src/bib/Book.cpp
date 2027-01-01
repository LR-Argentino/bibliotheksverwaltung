//
// Created by Luca Argentino on 28.12.2026.
//

#include "bib/Book.hpp"

#include <utility>

#include "bib/SearchForm.hpp"

namespace bib {
    namespace {
        std::string makeSearchKey(const std::string& title, const std::string& author, const std::string& isbn) {
            return toSearchForm(title) + searchKeySeparator + toSearchForm(author) + searchKeySeparator + toSearchForm(isbn);
        }
    }

    Book::Book(uint32_t id, std::string isbn, std::string title, std::string author, uint16_t year)
        : id_(id),
          isbn_(std::move(isbn)),
          title_(std::move(title)),
          author_(std::move(author)),
          year_(year),
          searchKey_(makeSearchKey(title_, author_, isbn_)) {}

    uint32_t Book::id() const { return id_; }
    const std::string& Book::isbn() const { return isbn_; }
    const std::string& Book::title() const { return title_; }
    const std::string& Book::author() const { return author_; }
    uint16_t Book::year() const { return year_; }
    BookStatus Book::status() const { return isAvailable() ? BookStatus::Available : BookStatus::Lent; }
    uint32_t Book::borrowerId() const { return borrowerId_; }
    const std::string& Book::searchKey() const { return searchKey_; }

    bool Book::isAvailable() const { return borrowerId_ == noId; }

    void Book::edit(std::string isbn, std::string title, std::string author, uint16_t year) {
        // Zuerst erzeugen: Scheitert das, ist das Buch noch unverändert.
        std::string searchKey = makeSearchKey(title, author, isbn);

        isbn_ = std::move(isbn);
        title_ = std::move(title);
        author_ = std::move(author);
        year_ = year;
        searchKey_ = std::move(searchKey);
    }

    void Book::lendTo(uint32_t memberId) {
        borrowerId_ = memberId;
    }

    void Book::markReturned() {
        borrowerId_ = noId;
    }
}
