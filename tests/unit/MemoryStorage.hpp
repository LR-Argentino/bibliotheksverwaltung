#ifndef BIBLIOTHEKSVERWALTUNG_MEMORYSTORAGE_HPP
#define BIBLIOTHEKSVERWALTUNG_MEMORYSTORAGE_HPP

#include <chrono>
#include <cstdint>
#include <utility>
#include <vector>

#include "bib/Clock.hpp"
#include "bib/IStorage.hpp"

namespace bib {
    // Speicher für Tests: hält alles im Arbeitsspeicher, es entsteht keine Datei.
    class MemoryStorage : public IStorage {
    public:
        explicit MemoryStorage(Clock clock) : clock_(std::move(clock)) {}

        Result<LibraryData> loadAll() override {
            return Result<LibraryData>::success(data_);
        }

        Result<std::chrono::sys_seconds> saveBooks(const std::vector<Book>& books,
                                                   std::uint32_t nextId) override {
            data_.books = {books, nextId};
            return Result<std::chrono::sys_seconds>::success(clock_());
        }

        Result<std::chrono::sys_seconds> saveMembers(const std::vector<Member>& members,
                                                     std::uint32_t nextId) override {
            data_.members = {members, nextId};
            return Result<std::chrono::sys_seconds>::success(clock_());
        }

        Result<std::chrono::sys_seconds> saveTransactions(const std::vector<Transaction>& transactions,
                                                          std::uint32_t nextId) override {
            data_.transactions = {transactions, nextId};
            return Result<std::chrono::sys_seconds>::success(clock_());
        }

    private:
        Clock clock_;
        LibraryData data_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_MEMORYSTORAGE_HPP
