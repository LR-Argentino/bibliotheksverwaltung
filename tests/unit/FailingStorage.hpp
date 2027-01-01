#ifndef BIBLIOTHEKSVERWALTUNG_FAILINGSTORAGE_HPP
#define BIBLIOTHEKSVERWALTUNG_FAILINGSTORAGE_HPP

#include <chrono>
#include <cstdint>
#include <string_view>
#include <vector>

#include "bib/ErrorCode.hpp"
#include "bib/IStorage.hpp"
#include "bib/Messages.hpp"

namespace bib {
    // Speicher für Tests: Laden liefert einen leeren Bestand, jedes Speichern scheitert.
    class FailingStorage : public IStorage {
    public:
        Result<LibraryData> loadAll() override {
            return Result<LibraryData>::success({});
        }

        Result<std::chrono::sys_seconds> saveBooks(const std::vector<Book>&, std::uint32_t) override {
            return storageError("buecher.dat");
        }

        Result<std::chrono::sys_seconds> saveMembers(const std::vector<Member>&, std::uint32_t) override {
            return storageError("ausleihende.dat");
        }

        Result<std::chrono::sys_seconds> saveTransactions(const std::vector<Transaction>&, std::uint32_t) override {
            return storageError("vorgaenge.dat");
        }

    private:
        static Result<std::chrono::sys_seconds> storageError(std::string_view fileName) {
            return Result<std::chrono::sys_seconds>::failure(ErrorCode::StorageError, storageErrorMessage(fileName));
        }
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_FAILINGSTORAGE_HPP
