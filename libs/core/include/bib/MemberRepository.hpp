#ifndef BIBLIOTHEKSVERWALTUNG_MEMBERREPOSITORY_HPP
#define BIBLIOTHEKSVERWALTUNG_MEMBERREPOSITORY_HPP

#include <cstdint>
#include <string_view>
#include <vector>

#include "bib/Id.hpp"
#include "bib/Member.hpp"
#include "bib/StoredList.hpp"

namespace bib {
    // Verwaltet die Personen im Arbeitsspeicher, immer nach ID sortiert.
    class MemberRepository {
    public:
        MemberRepository() = default;

        // Übernimmt einen geladenen Bestand. Er muss sortiert sein, wie ihn das Repository gespeichert hat.
        explicit MemberRepository(StoredList<Member> stored);

        const std::vector<Member>& members() const;

        // Die ID für die nächste neue Person.
        std::uint32_t nextId() const;

        // Erwartet eine Person, die mit nextId() erzeugt wurde. Nur so bleibt die Liste sortiert.
        void add(Member member);

        // Ersetzt die Person mit derselben ID. Liefert false, wenn es diese Person nicht gibt.
        bool update(Member member);

        // Liefert false, wenn es die Person nicht gibt. Die ID wird nicht erneut vergeben.
        bool remove(std::uint32_t id);

        // Nimmt das letzte add() zurück, auch die vergebene ID. Nur direkt nach add() aufrufen.
        void undoAdd();

        // Nimmt remove() zurück: fügt die Person an der alten Stelle wieder ein.
        void restore(Member member);

        // Liefert nullptr, wenn es die Person nicht gibt.
        // Der Zeiger gilt nur bis zur nächsten Änderung am Repository.
        const Member* findById(std::uint32_t id) const;

        // Sucht in Vorname, Nachname, E-Mail und Ausweis-Nr. Ein leerer Suchbegriff passt zu jeder Person.
        std::vector<Member> search(std::string_view query) const;

    private:
        // Die Stelle der Person in members_, oder members_.end(), wenn es die Person nicht gibt.
        std::vector<Member>::const_iterator positionOf(std::uint32_t id) const;

        std::vector<Member> members_;
        std::uint32_t nextId_ = firstId;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_MEMBERREPOSITORY_HPP
