#ifndef BIBLIOTHEKSVERWALTUNG_BOOKREPOSITORY_HPP
#define BIBLIOTHEKSVERWALTUNG_BOOKREPOSITORY_HPP

#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

#include "bib/Book.hpp"
#include "bib/BookStatus.hpp"
#include "bib/Id.hpp"
#include "bib/StoredList.hpp"

namespace bib {
    // Verwaltet die Bücher im Arbeitsspeicher, immer nach ID sortiert.
    class BookRepository {
    public:
        BookRepository() = default;

        // Übernimmt einen geladenen Bestand. Er muss sortiert sein, wie ihn das Repository gespeichert hat.
        explicit BookRepository(StoredList<Book> stored);

        const std::vector<Book>& books() const;

        // Die ID für das nächste neue Buch.
        std::uint32_t nextId() const;

        // Erwartet ein Buch, das mit nextId() erzeugt wurde. Nur so bleibt die Liste sortiert.
        void add(Book book);

        // Ersetzt das Buch mit derselben ID. Liefert false, wenn es dieses Buch nicht gibt.
        bool update(Book book);

        // Liefert false, wenn es das Buch nicht gibt. Die ID wird nicht erneut vergeben.
        bool remove(std::uint32_t id);

        // Nimmt das letzte add() zurück, auch die vergebene ID. Nur direkt nach add() aufrufen.
        void undoAdd();

        // Nimmt remove() zurück: fügt das Buch an der alten Stelle wieder ein.
        void restore(Book book);

        // Liefert nullptr, wenn es das Buch nicht gibt.
        // Der Zeiger gilt nur bis zur nächsten Änderung am Repository.
        const Book* findById(std::uint32_t id) const;

        // Sucht in Titel, Autor, ISBN und Buch-ID. Ein leerer Suchbegriff passt zu jedem Buch,
        // ohne status werden verfügbare und ausgeliehene Bücher geliefert.
        std::vector<Book> search(std::string_view query, std::optional<BookStatus> status) const;

        // Alle Bücher, die diese Person gerade ausgeliehen hat.
        std::vector<Book> findByBorrower(std::uint32_t memberId) const;

    private:
        // Die Stelle des Buchs in books_, oder books_.end(), wenn es das Buch nicht gibt.
        std::vector<Book>::const_iterator positionOf(std::uint32_t id) const;

        std::vector<Book> books_;
        std::uint32_t nextId_ = firstId;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_BOOKREPOSITORY_HPP
