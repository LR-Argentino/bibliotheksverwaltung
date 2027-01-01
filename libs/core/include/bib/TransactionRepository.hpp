#ifndef BIBLIOTHEKSVERWALTUNG_TRANSACTIONREPOSITORY_HPP
#define BIBLIOTHEKSVERWALTUNG_TRANSACTIONREPOSITORY_HPP

#include <chrono>
#include <cstdint>
#include <optional>
#include <vector>

#include "bib/Id.hpp"
#include "bib/StoredList.hpp"
#include "bib/Transaction.hpp"

namespace bib {
    // Verwaltet die Vorgänge im Arbeitsspeicher, immer nach Zeitpunkt sortiert.
    // Vorgänge werden nur angehängt und nie geändert.
    class TransactionRepository {
    public:
        TransactionRepository() = default;

        // Übernimmt einen geladenen Bestand. Er muss sortiert sein, wie ihn das Repository gespeichert hat.
        explicit TransactionRepository(StoredList<Transaction> stored);

        const std::vector<Transaction>& transactions() const;

        // Die ID für den nächsten neuen Vorgang.
        std::uint32_t nextId() const;

        // Erwartet einen Vorgang, der mit nextId() erzeugt wurde.
        // Liegt sein Zeitpunkt vor dem letzten Vorgang (Uhr zurückgestellt), erhält er dessen Zeitpunkt.
        void add(Transaction transaction);

        // Nimmt das letzte add() zurück, auch die vergebene ID. Nur direkt nach add() aufrufen
        // und nur, wenn der Vorgang nicht gespeichert werden konnte.
        void undoAdd();

        // Alle Vorgänge dieses Tages in Ortszeit, der älteste zuerst.
        std::vector<Transaction> findByDate(std::chrono::year_month_day date) const;

        // Zeitpunkt der letzten Ausleihe dieses Buchs, oder nullopt, wenn es nie ausgeliehen wurde.
        std::optional<std::chrono::sys_seconds> lastLendOf(std::uint32_t bookId) const;

    private:
        std::vector<Transaction> transactions_;
        std::uint32_t nextId_ = firstId;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_TRANSACTIONREPOSITORY_HPP
