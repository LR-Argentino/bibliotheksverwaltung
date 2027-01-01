#ifndef BIBLIOTHEKSVERWALTUNG_LIBRARYSERVICE_HPP
#define BIBLIOTHEKSVERWALTUNG_LIBRARYSERVICE_HPP

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>
#include <variant>
#include <vector>

#include "bib/Book.hpp"
#include "bib/BookInput.hpp"
#include "bib/BookRepository.hpp"
#include "bib/BookStatus.hpp"
#include "bib/Clock.hpp"
#include "bib/DailyReport.hpp"
#include "bib/IStorage.hpp"
#include "bib/Logger.hpp"
#include "bib/Member.hpp"
#include "bib/MemberInput.hpp"
#include "bib/MemberRepository.hpp"
#include "bib/Result.hpp"
#include "bib/Transaction.hpp"
#include "bib/TransactionRepository.hpp"
#include "bib/TransactionType.hpp"
#include "bib/Validator.hpp"

namespace bib {
    // Einzige Schnittstelle der Oberfläche zur Anwendungslogik, mit einer Funktion je Anwendungsfall.
    // Ablauf jeder Änderung: Eingabe prüfen, Geschäftsregeln prüfen, Repository ändern, speichern.
    // Scheitert das Speichern, wird die Änderung zurückgenommen. Ausnahmen werden zu InternalError.
    class LibraryService {
    public:
        // Speicher und Logger gehören dem Aufrufer und müssen länger leben als der LibraryService.
        // Ohne Logger wird nichts protokolliert.
        LibraryService(IStorage& storage, Clock clock, const Logger* logger = nullptr);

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

        // Liefert den gebuchten Vorgang. Ein verliehenes Buch wird nicht erneut ausgeliehen.
        Result<Transaction> lendBook(std::uint32_t memberId, std::uint32_t bookId);

        // Liefert den gebuchten Vorgang. Ein verfügbares Buch kann nicht zurückgegeben werden.
        Result<Transaction> returnBook(std::uint32_t bookId);

        // Ein leerer Suchbegriff passt zu jedem Datensatz, ohne status gilt kein Statusfilter.
        Result<std::vector<Book>> searchBooks(std::string_view query, std::optional<BookStatus> status) const;
        Result<std::vector<Member>> searchMembers(std::string_view query) const;

        // Liefern den Datensatz zur ID oder NotFound.
        Result<Book> findBook(std::uint32_t id) const;
        Result<Member> findMember(std::uint32_t id) const;

        // Prüfen eine Eingabe, ohne etwas zu ändern. Der Wert ist die bereinigte Eingabe.
        Result<BookInput> validateBook(const BookInput& input) const;
        Result<MemberInput> validateMember(const MemberInput& input) const;

        // Alle Bücher, die diese Person gerade ausgeliehen hat.
        Result<std::vector<Book>> loansOfMember(std::uint32_t memberId) const;

        // Seit wann das Buch ausgeliehen ist. Leer, wenn es gerade verfügbar ist.
        Result<std::optional<std::chrono::sys_seconds>> lendDate(std::uint32_t bookId) const;

        // Ausleihen und Rückgaben dieses Tages in Ortszeit.
        Result<DailyReport> dailyReport(std::chrono::year_month_day date) const;

        // Leer, wenn noch nie gespeichert wurde.
        Result<std::optional<std::chrono::sys_seconds>> lastSaved() const;

    private:
        // Speichern jeweils die ganze Liste.
        Result<std::monostate> saveBooks();
        Result<std::monostate> saveMembers();
        Result<std::monostate> saveTransactions();

        // Gemeinsamer Teil von Ausleihe und Rückgabe: übernimmt das geänderte Buch,
        // hängt den Vorgang an und speichert beides. Scheitert eine Datei, gilt wieder der alte Stand.
        Result<Transaction> recordTransaction(TransactionType type, Book changed, const Member& member);

        // Protokolliert einen Aufruf, der bei start begonnen hat und jetzt fertig ist.
        void log(std::string_view operation, std::size_t hits, std::chrono::steady_clock::time_point start) const;

        IStorage& storage_;
        Clock clock_;
        const Logger* logger_;
        Validator validator_;
        BookRepository books_;
        MemberRepository members_;
        TransactionRepository transactions_;
        std::optional<std::chrono::sys_seconds> lastSaved_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_LIBRARYSERVICE_HPP
