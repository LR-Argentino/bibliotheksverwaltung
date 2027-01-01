//
// Created by Luca Argentino on 28.12.2026.
//

#ifndef BIBLIOTHEKSVERWALTUNG_BOOK_HPP
#define BIBLIOTHEKSVERWALTUNG_BOOK_HPP

#include <string>

#include "bib/BookStatus.hpp"
#include "bib/Id.hpp"

namespace bib {
    class Book {
    public:
        Book(uint32_t id, std::string isbn, std::string title, std::string author, uint16_t year);

        uint32_t id() const;
        const std::string& isbn() const;
        const std::string& title() const;
        const std::string& author() const;
        uint16_t year() const;
        BookStatus status() const;
        uint32_t borrowerId() const;
        const std::string& searchKey() const;

        bool isAvailable() const;

        void edit(std::string isbn, std::string title, std::string author, uint16_t year);
        void lendTo(uint32_t memberId);
        void markReturned();

    private:
        uint32_t id_;
        std::string isbn_;
        std::string title_;
        std::string author_;
        uint16_t year_;
        uint32_t borrowerId_ = noId;
        std::string searchKey_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_BOOK_HPP
