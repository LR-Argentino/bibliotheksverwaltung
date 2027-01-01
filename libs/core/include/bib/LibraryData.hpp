#ifndef BIBLIOTHEKSVERWALTUNG_LIBRARYDATA_HPP
#define BIBLIOTHEKSVERWALTUNG_LIBRARYDATA_HPP

#include "bib/Book.hpp"
#include "bib/Member.hpp"
#include "bib/StoredList.hpp"
#include "bib/Transaction.hpp"

namespace bib {
    // Der gesamte Bestand, wie ihn IStorage::loadAll liefert.
    struct LibraryData {
        StoredList<Book> books;
        StoredList<Member> members;
        StoredList<Transaction> transactions;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_LIBRARYDATA_HPP
