#include "bib/FileFormat.hpp"

#include <cstddef>
#include <optional>
#include <utility>

#include "bib/BinaryReader.hpp"
#include "bib/BinaryWriter.hpp"
#include "bib/Crc32.hpp"
#include "bib/ErrorCode.hpp"
#include "bib/FileHeader.hpp"
#include "bib/Messages.hpp"
#include "bib/RecordFormat.hpp"

namespace bib {
    namespace {
        constexpr std::size_t checksumSize = sizeof(std::uint32_t);

        // Aufbau einer Datei: Kopf, Datensätze, Prüfsumme über alles davor.
        template <typename T>
        std::vector<std::uint8_t> encodeFile(const FileSignature& signature, const std::vector<T>& items,
                                             std::uint32_t nextId, void (*writeRecord)(BinaryWriter&, const T&)) {
            BinaryWriter writer;
            writeHeader(writer, {
                .signature = signature,
                .nextId = nextId,
                .count = static_cast<std::uint32_t>(items.size()),
            });
            for (const T& item : items) {
                writeRecord(writer, item);
            }
            writer.writeU32(crc32(writer.bytes()));

            return writer.bytes();
        }

        bool hasValidChecksum(std::span<const std::uint8_t> bytes) {
            BinaryReader checksum(bytes.last(checksumSize));
            return checksum.readU32() == crc32(bytes.first(bytes.size() - checksumSize));
        }

        // Gegenstück zu encodeFile. Prüft Kennung, Version, Prüfsumme und dann die Datensätze.
        template <typename T>
        Result<StoredList<T>> decodeFile(std::string_view fileName, const FileSignature& signature,
                                         std::span<const std::uint8_t> bytes,
                                         std::optional<T> (*readRecord)(BinaryReader&)) {
            const auto corrupt = [fileName] {
                return Result<StoredList<T>>::failure(ErrorCode::CorruptFile, corruptFileMessage(fileName));
            };

            if (bytes.size() < fileHeaderSize + checksumSize) {
                return corrupt();
            }
            BinaryReader reader(bytes.first(bytes.size() - checksumSize));
            const auto header = readHeader(reader);
            if (!header || header->signature != signature) {
                return corrupt();
            }
            if (header->version != formatVersion) {
                return Result<StoredList<T>>::failure(
                    ErrorCode::CorruptFile, unknownVersionMessage(fileName, header->version, formatVersion));
            }
            if (!hasValidChecksum(bytes)) {
                return corrupt();
            }

            StoredList<T> list;
            list.nextId = header->nextId;
            for (std::uint32_t i = 0; i < header->count; ++i) {
                auto record = readRecord(reader);
                if (!record) {
                    return corrupt();
                }
                list.items.push_back(std::move(*record));
            }
            // Übrige Bytes gingen beim nächsten Speichern verloren.
            if (!reader.atEnd()) {
                return corrupt();
            }
            return Result<StoredList<T>>::success(std::move(list));
        }
    }

    std::vector<std::uint8_t> encodeBooks(const std::vector<Book>& books, std::uint32_t nextId) {
        return encodeFile(bookSignature, books, nextId, writeBook);
    }

    std::vector<std::uint8_t> encodeMembers(const std::vector<Member>& members, std::uint32_t nextId) {
        return encodeFile(memberSignature, members, nextId, writeMember);
    }

    std::vector<std::uint8_t> encodeTransactions(const std::vector<Transaction>& transactions, std::uint32_t nextId) {
        return encodeFile(transactionSignature, transactions, nextId, writeTransaction);
    }

    Result<StoredList<Book>> decodeBooks(std::string_view fileName, std::span<const std::uint8_t> bytes) {
        return decodeFile(fileName, bookSignature, bytes, readBook);
    }

    Result<StoredList<Member>> decodeMembers(std::string_view fileName, std::span<const std::uint8_t> bytes) {
        return decodeFile(fileName, memberSignature, bytes, readMember);
    }

    Result<StoredList<Transaction>> decodeTransactions(std::string_view fileName, std::span<const std::uint8_t> bytes) {
        return decodeFile(fileName, transactionSignature, bytes, readTransaction);
    }
}
