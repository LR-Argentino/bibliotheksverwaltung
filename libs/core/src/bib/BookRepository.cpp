#include "bib/BookRepository.hpp"

#include <algorithm>
#include <cstddef>
#include <string>
#include <utility>

#include "bib/IdFormat.hpp"
#include "bib/InputCleaning.hpp"
#include "bib/SearchForm.hpp"

namespace bib {
    namespace {
        // Der Suchbegriff in allen Formen, die verglichen werden. Einmal je Suche berechnet, nicht je Buch.
        struct BookQuery {
            std::string text;
            std::string isbn;
            std::optional<std::uint32_t> id;
        };

        BookQuery makeBookQuery(std::string_view query) {
            return BookQuery{
                .text = toSearchForm(cleanText(query)),
                .isbn = cleanIsbn(query),
                .id = parseBookId(query).value(),
            };
        }

        bool contains(const std::string& text, const std::string& part) {
            return text.find(part) != std::string::npos;
        }

        bool matches(const Book& book, const BookQuery& query) {
            // Besteht der Suchbegriff nur aus Bindestrichen, ist query.isbn leer und würde zu jedem Buch passen.
            return contains(book.searchKey(), query.text)
                || (!query.isbn.empty() && contains(book.isbn(), query.isbn))
                || query.id == book.id();
        }
    }

    BookRepository::BookRepository(StoredList<Book> stored)
        : books_(std::move(stored.items)),
          nextId_(stored.nextId) {}

    const std::vector<Book>& BookRepository::books() const {
        return books_;
    }

    std::uint32_t BookRepository::nextId() const {
        return nextId_;
    }

    void BookRepository::add(Book book) {
        const std::uint32_t id = book.id();
        books_.push_back(std::move(book));
        nextId_ = id + 1;
    }

    bool BookRepository::update(Book book) {
        const auto position = positionOf(book.id());
        if (position == books_.end()) {
            return false;
        }

        // positionOf erlaubt nur Lesen, zum Ändern führt der Weg über den Index.
        const auto index = static_cast<std::size_t>(position - books_.begin());
        books_[index] = std::move(book);
        return true;
    }

    bool BookRepository::remove(std::uint32_t id) {
        const auto position = positionOf(id);
        if (position == books_.end()) {
            return false;
        }

        books_.erase(position);
        return true;
    }

    void BookRepository::undoAdd() {
        nextId_ = books_.back().id();
        books_.pop_back();
    }

    void BookRepository::restore(Book book) {
        const auto position = std::lower_bound(
            books_.begin(), books_.end(), book.id(),
            [](const Book& other, std::uint32_t id) { return other.id() < id; });
        books_.insert(position, std::move(book));
    }

    const Book* BookRepository::findById(std::uint32_t id) const {
        const auto position = positionOf(id);
        return position == books_.end() ? nullptr : &*position;
    }

    std::vector<Book> BookRepository::search(std::string_view query, std::optional<BookStatus> status) const {
        const BookQuery bookQuery = makeBookQuery(query);

        std::vector<Book> found;
        for (const Book& book : books_) {
            const bool statusMatches = !status.has_value() || book.status() == *status;
            if (statusMatches && matches(book, bookQuery)) {
                found.push_back(book);
            }
        }
        return found;
    }

    std::vector<Book> BookRepository::findByBorrower(std::uint32_t memberId) const {
        std::vector<Book> found;
        for (const Book& book : books_) {
            if (!book.isAvailable() && book.borrowerId() == memberId) {
                found.push_back(book);
            }
        }
        return found;
    }

    std::vector<Book>::const_iterator BookRepository::positionOf(std::uint32_t id) const {
        const auto position = std::lower_bound(
            books_.begin(), books_.end(), id,
            [](const Book& book, std::uint32_t searchedId) { return book.id() < searchedId; });

        // lower_bound liefert das erste Buch mit mindestens dieser ID, das kann auch ein anderes sein.
        if (position == books_.end() || position->id() != id) {
            return books_.end();
        }
        return position;
    }
}
