#ifndef BIBLIOTHEKSVERWALTUNG_LIBRARYSERVICE_HPP
#define BIBLIOTHEKSVERWALTUNG_LIBRARYSERVICE_HPP

#include <cstdint>
#include <variant>

#include "bib/Book.hpp"
#include "bib/BookInput.hpp"
#include "bib/BookRepository.hpp"
#include "bib/Clock.hpp"
#include "bib/IStorage.hpp"
#include "bib/Member.hpp"
#include "bib/MemberInput.hpp"
#include "bib/MemberRepository.hpp"
#include "bib/Result.hpp"
#include "bib/TransactionRepository.hpp"
#include "bib/Validator.hpp"

namespace bib {
    // Einzige Schnittstelle der Oberfläche zur Anwendungslogik, mit einer Funktion je Anwendungsfall.
    // Ablauf jeder Änderung: Eingabe prüfen, Geschäftsregeln prüfen, Repository ändern, speichern.
    class LibraryService {
    public:
        // Der Speicher gehört dem Aufrufer und muss länger leben als der LibraryService.
        LibraryService(IStorage& storage, Clock clock);

        LibraryService(const LibraryService&) = delete;
        LibraryService& operator=(const LibraryService&) = delete;

        // Ersetzt den Bestand im Arbeitsspeicher durch den gespeicherten. Bei einem Fehler bleibt er unverändert.
        Result<std::monostate> load();

        // Liefert das angelegte Buch mit seiner neuen ID.
        Result<Book> addBook(const BookInput& input);

        // Liefert das geänderte Buch. Eine laufende Ausleihe bleibt bestehen.
        Result<Book> updateBook(std::uint32_t id, const BookInput& input);

        // Liefert das gelöschte Buch. Ein ausgeliehenes Buch wird nicht gelöscht.
        Result<Book> deleteBook(std::uint32_t id);

        // Liefert die angelegte Person mit ihrer neuen ID.
        Result<Member> addMember(const MemberInput& input);

        // Liefert die geänderte Person.
        Result<Member> updateMember(std::uint32_t id, const MemberInput& input);

        // Liefert die gelöschte Person. Mit offenen Ausleihen wird sie nicht gelöscht.
        Result<Member> deleteMember(std::uint32_t id);

    private:
        // Speichert alle Bücher und liefert bei Erfolg das betroffene Buch.
        Result<Book> saveBooks(Book affected);

        // Speichert alle Personen und liefert bei Erfolg die betroffene Person.
        Result<Member> saveMembers(Member affected);

        IStorage& storage_;
        Validator validator_;
        BookRepository books_;
        MemberRepository members_;
        TransactionRepository transactions_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_LIBRARYSERVICE_HPP
