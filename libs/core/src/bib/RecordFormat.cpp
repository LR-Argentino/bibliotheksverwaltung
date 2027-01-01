#include "bib/RecordFormat.hpp"

#include <chrono>
#include <cstdint>

namespace bib {
    namespace {
        // Eigene Werte für die Datei: Eine neue Reihenfolge im enum ändert das Format nicht.
        constexpr std::uint8_t availableByte = 0;
        constexpr std::uint8_t lentByte = 1;
        constexpr std::uint8_t lendByte = 0;
        constexpr std::uint8_t returnByte = 1;

        std::optional<TransactionType> toTransactionType(std::uint8_t byte) {
            switch (byte) {
                case lendByte: return TransactionType::Lend;
                case returnByte: return TransactionType::Return;
                default: return std::nullopt;
            }
        }
    }

    void writeBook(BinaryWriter& writer, const Book& book) {
        writer.writeU32(book.id());
        writer.writeString(book.isbn());
        writer.writeString(book.title());
        writer.writeString(book.author());
        writer.writeU16(book.year());
        writer.writeU8(book.isAvailable() ? availableByte : lentByte);
        writer.writeU32(book.borrowerId());
    }

    void writeMember(BinaryWriter& writer, const Member& member) {
        writer.writeU32(member.id());
        writer.writeString(member.firstName());
        writer.writeString(member.lastName());
        writer.writeString(member.email());
    }

    void writeTransaction(BinaryWriter& writer, const Transaction& transaction) {
        writer.writeU32(transaction.id);
        writer.writeU8(transaction.type == TransactionType::Lend ? lendByte : returnByte);
        writer.writeU32(transaction.bookId);
        writer.writeU32(transaction.memberId);
        writer.writeI64(transaction.timestamp.time_since_epoch().count());
        writer.writeString(transaction.bookTitle);
        writer.writeString(transaction.memberName);
    }

    std::optional<Book> readBook(BinaryReader& reader) {
        const auto id = reader.readU32();
        const auto isbn = reader.readString();
        const auto title = reader.readString();
        const auto author = reader.readString();
        const auto year = reader.readU16();
        // Der Status wird nicht ausgewertet, Book leitet ihn aus borrowerId ab.
        const auto status = reader.readU8();
        const auto borrowerId = reader.readU32();
        if (!id || !isbn || !title || !author || !year || !status || !borrowerId) {
            return std::nullopt;
        }

        Book book(*id, *isbn, *title, *author, *year);
        book.lendTo(*borrowerId);
        return book;
    }

    std::optional<Member> readMember(BinaryReader& reader) {
        const auto id = reader.readU32();
        const auto firstName = reader.readString();
        const auto lastName = reader.readString();
        const auto email = reader.readString();
        if (!id || !firstName || !lastName || !email) {
            return std::nullopt;
        }

        return Member(*id, *firstName, *lastName, *email);
    }

    std::optional<Transaction> readTransaction(BinaryReader& reader) {
        const auto id = reader.readU32();
        const auto typeByte = reader.readU8();
        const auto bookId = reader.readU32();
        const auto memberId = reader.readU32();
        const auto timestamp = reader.readI64();
        const auto bookTitle = reader.readString();
        const auto memberName = reader.readString();
        if (!id || !typeByte || !bookId || !memberId || !timestamp || !bookTitle || !memberName) {
            return std::nullopt;
        }

        const auto type = toTransactionType(*typeByte);
        if (!type) {
            return std::nullopt;
        }

        return Transaction{
            .id = *id,
            .type = *type,
            .bookId = *bookId,
            .memberId = *memberId,
            .timestamp = std::chrono::sys_seconds{std::chrono::seconds{*timestamp}},
            .bookTitle = *bookTitle,
            .memberName = *memberName,
        };
    }
}
