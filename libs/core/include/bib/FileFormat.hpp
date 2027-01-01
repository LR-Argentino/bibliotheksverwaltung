#ifndef BIBLIOTHEKSVERWALTUNG_FILEFORMAT_HPP
#define BIBLIOTHEKSVERWALTUNG_FILEFORMAT_HPP

#include <cstdint>
#include <span>
#include <string_view>
#include <vector>

#include "bib/Book.hpp"
#include "bib/Member.hpp"
#include "bib/Result.hpp"
#include "bib/StoredList.hpp"
#include "bib/Transaction.hpp"

// Inhalt einer ganzen Datei als Bytes: Kopf, Datensätze, Prüfsumme. Greift nicht auf Dateien zu.
namespace bib {
    std::vector<std::uint8_t> encodeBooks(const std::vector<Book>& books, std::uint32_t nextId);
    std::vector<std::uint8_t> encodeMembers(const std::vector<Member>& members, std::uint32_t nextId);
    std::vector<std::uint8_t> encodeTransactions(const std::vector<Transaction>& transactions, std::uint32_t nextId);

    // Liefern CorruptFile, wenn die Bytes ungültig sind. fileName steht nur in der Meldung.
    Result<StoredList<Book>> decodeBooks(std::string_view fileName, std::span<const std::uint8_t> bytes);
    Result<StoredList<Member>> decodeMembers(std::string_view fileName, std::span<const std::uint8_t> bytes);
    Result<StoredList<Transaction>> decodeTransactions(std::string_view fileName, std::span<const std::uint8_t> bytes);
}

#endif //BIBLIOTHEKSVERWALTUNG_FILEFORMAT_HPP
