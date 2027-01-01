#ifndef BIBLIOTHEKSVERWALTUNG_RECORDFORMAT_HPP
#define BIBLIOTHEKSVERWALTUNG_RECORDFORMAT_HPP

#include <optional>

#include "bib/BinaryReader.hpp"
#include "bib/BinaryWriter.hpp"
#include "bib/Book.hpp"
#include "bib/Member.hpp"
#include "bib/Transaction.hpp"

// Aufbau der einzelnen Datensätze in den Dateien. searchKey wird nie gespeichert.
// Die Lesefunktionen liefern nichts, wenn der Datensatz unvollständig oder ungültig ist.
namespace bib {
    void writeBook(BinaryWriter& writer, const Book& book);
    void writeMember(BinaryWriter& writer, const Member& member);
    void writeTransaction(BinaryWriter& writer, const Transaction& transaction);

    std::optional<Book> readBook(BinaryReader& reader);
    std::optional<Member> readMember(BinaryReader& reader);
    std::optional<Transaction> readTransaction(BinaryReader& reader);
}

#endif //BIBLIOTHEKSVERWALTUNG_RECORDFORMAT_HPP
