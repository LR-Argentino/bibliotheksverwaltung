#ifndef BIBLIOTHEKSVERWALTUNG_ISTORAGE_HPP
#define BIBLIOTHEKSVERWALTUNG_ISTORAGE_HPP

#include <chrono>
#include <cstdint>
#include <vector>

#include "bib/Book.hpp"
#include "bib/LibraryData.hpp"
#include "bib/Member.hpp"
#include "bib/Result.hpp"
#include "bib/Transaction.hpp"

namespace bib {
    // Schnittstelle zum Speicher. Speichern ersetzt die bisherige Liste
    // und liefert den Speicherzeitpunkt. Bei einem Fehler oder einer Ausnahme
    // bleibt die bisherige Liste gespeichert.
    class IStorage {
    public:
        IStorage() = default;
        IStorage(const IStorage&) = delete;
        IStorage& operator=(const IStorage&) = delete;
        virtual ~IStorage() = default;

        virtual Result<LibraryData> loadAll() = 0;

        virtual Result<std::chrono::sys_seconds> saveBooks(const std::vector<Book>& books,
                                                           std::uint32_t nextId) = 0;
        virtual Result<std::chrono::sys_seconds> saveMembers(const std::vector<Member>& members,
                                                             std::uint32_t nextId) = 0;
        virtual Result<std::chrono::sys_seconds> saveTransactions(const std::vector<Transaction>& transactions,
                                                                  std::uint32_t nextId) = 0;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_ISTORAGE_HPP
