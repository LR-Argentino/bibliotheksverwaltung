#ifndef BIBLIOTHEKSVERWALTUNG_RECORDTEXT_HPP
#define BIBLIOTHEKSVERWALTUNG_RECORDTEXT_HPP

#include <QString>

#include "bib/BookStatus.hpp"

namespace bib {
    class Book;
    class LibraryService;
    class Member;
}

namespace bib::app {
    // Texte zu Büchern und Personen, die in mehreren Ansichten gleich lauten.

    // "Verfügbar" oder "Ausgeliehen".
    QString statusText(BookStatus status);

    // "Lena Hoffmann".
    QString fullName(const Member& member);

    // "Ausgeliehen an Lena Hoffmann (A-0042)", darunter "seit 07.12.2026". Leer bei einem verfügbaren Buch.
    QString borrowerText(const LibraryService& service, const Book& book);
}

#endif //BIBLIOTHEKSVERWALTUNG_RECORDTEXT_HPP
