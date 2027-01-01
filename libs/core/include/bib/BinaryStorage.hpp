#ifndef BIBLIOTHEKSVERWALTUNG_BINARYSTORAGE_HPP
#define BIBLIOTHEKSVERWALTUNG_BINARYSTORAGE_HPP

#include <chrono>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <span>
#include <string_view>
#include <vector>

#include "bib/Book.hpp"
#include "bib/Clock.hpp"
#include "bib/FileHeader.hpp"
#include "bib/IStorage.hpp"
#include "bib/LibraryData.hpp"
#include "bib/Member.hpp"
#include "bib/Result.hpp"
#include "bib/Transaction.hpp"

namespace bib {
    // Speichert den Bestand in drei Binärdateien. Der Ordner entsteht beim ersten Speichern.
    class BinaryStorage : public IStorage {
    public:
        BinaryStorage(std::filesystem::path folder, Clock clock);

        // Eine fehlende Datei zählt als leerer Bestand.
        Result<LibraryData> loadAll() override;

        Result<std::chrono::sys_seconds> saveBooks(const std::vector<Book>& books, std::uint32_t nextId) override;
        Result<std::chrono::sys_seconds> saveMembers(const std::vector<Member>& members,
                                                     std::uint32_t nextId) override;
        Result<std::chrono::sys_seconds> saveTransactions(const std::vector<Transaction>& transactions,
                                                          std::uint32_t nextId) override;

        // Leer, wenn die Datei fehlt oder der Kopf unvollständig ist.
        static std::optional<FileHeader> readHeader(const std::filesystem::path& file);

        // Schreibt erst eine temporäre Datei und ersetzt dann die alte.
        // Bei false ist die alte Datei unverändert.
        static bool writeAtomic(const std::filesystem::path& path, std::span<const std::uint8_t> data);

    private:
        Result<std::chrono::sys_seconds> saveFile(std::string_view fileName, std::span<const std::uint8_t> data);

        std::filesystem::path folder_;
        Clock clock_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_BINARYSTORAGE_HPP
