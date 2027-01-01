#include "bib/BinaryStorage.hpp"

#include <cstddef>
#include <fstream>
#include <ios>
#include <iterator>
#include <string>
#include <system_error>
#include <utility>

#include "bib/BinaryReader.hpp"
#include "bib/BinaryWriter.hpp"
#include "bib/Crc32.hpp"
#include "bib/ErrorCode.hpp"
#include "bib/Messages.hpp"
#include "bib/RecordFormat.hpp"
#include "bib/StoredList.hpp"

namespace bib {
    namespace fs = std::filesystem;

    namespace {
        constexpr std::string_view booksFileName = "buecher.dat";
        constexpr std::string_view membersFileName = "ausleihende.dat";
        constexpr std::string_view transactionsFileName = "vorgaenge.dat";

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

        template <typename T>
        Result<StoredList<T>> loadFile(const fs::path& folder, std::string_view fileName,
                                       const FileSignature& signature,
                                       std::optional<T> (*readRecord)(BinaryReader&)) {
            const fs::path file = folder / fileName;
            std::error_code error;
            if (fs::status(file, error).type() == fs::file_type::not_found) {
                return Result<StoredList<T>>::success({});
            }

            // Lässt sich die Datei nicht lesen, bleibt bytes leer und gilt als beschädigt.
            std::ifstream in(file, std::ios::binary);
            const std::vector<std::uint8_t> bytes{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
            return decodeFile(fileName, signature, bytes, readRecord);
        }

        // Öffnet die Datei zum Schreiben, ohne sie zu verändern.
        bool isWritable(const fs::path& file) {
            return std::fstream(file, std::ios::in | std::ios::out | std::ios::binary).is_open();
        }
    }

    BinaryStorage::BinaryStorage(fs::path folder, Clock clock)
        : folder_(std::move(folder)),
          clock_(std::move(clock)) {}

    Result<LibraryData> BinaryStorage::loadAll() {
        const auto books = loadFile(folder_, booksFileName, bookSignature, readBook);
        if (!books.ok()) {
            return Result<LibraryData>::failure(books.code(), books.message());
        }
        const auto members = loadFile(folder_, membersFileName, memberSignature, readMember);
        if (!members.ok()) {
            return Result<LibraryData>::failure(members.code(), members.message());
        }
        const auto transactions = loadFile(folder_, transactionsFileName, transactionSignature, readTransaction);
        if (!transactions.ok()) {
            return Result<LibraryData>::failure(transactions.code(), transactions.message());
        }

        return Result<LibraryData>::success({*books.value(), *members.value(), *transactions.value()});
    }

    Result<std::chrono::sys_seconds> BinaryStorage::saveBooks(const std::vector<Book>& books, std::uint32_t nextId) {
        return saveFile(booksFileName, encodeFile(bookSignature, books, nextId, writeBook));
    }

    Result<std::chrono::sys_seconds> BinaryStorage::saveMembers(const std::vector<Member>& members,
                                                                std::uint32_t nextId) {
        return saveFile(membersFileName, encodeFile(memberSignature, members, nextId, writeMember));
    }

    Result<std::chrono::sys_seconds> BinaryStorage::saveTransactions(const std::vector<Transaction>& transactions,
                                                                     std::uint32_t nextId) {
        return saveFile(transactionsFileName,
                        encodeFile(transactionSignature, transactions, nextId, writeTransaction));
    }

    std::optional<FileHeader> BinaryStorage::readHeader(const fs::path& file) {
        std::ifstream in(file, std::ios::binary);
        std::vector<std::uint8_t> bytes;
        char character = 0;
        while (bytes.size() < fileHeaderSize && in.get(character)) {
            bytes.push_back(static_cast<std::uint8_t>(character));
        }

        BinaryReader reader(bytes);
        return bib::readHeader(reader);
    }

    bool BinaryStorage::writeAtomic(const fs::path& path, std::span<const std::uint8_t> data) {
        std::error_code error;
        // macOS würde auch eine schreibgeschützte Datei ersetzen, Windows nicht.
        if (fs::is_regular_file(path, error) && !isWritable(path)) {
            return false;
        }

        fs::path temporary = path;
        temporary += ".tmp";
        std::ofstream out(temporary, std::ios::binary);
        if (!out) {
            return false;
        }
        for (const std::uint8_t byte : data) {
            out.put(static_cast<char>(byte));
        }
        // Vor dem Umbenennen schließen: Windows ersetzt keine geöffnete Datei.
        out.close();

        const bool written = !out.fail();
        if (written) {
            fs::rename(temporary, path, error);
        }
        if (!written || error) {
            std::error_code ignored;
            fs::remove(temporary, ignored);
            return false;
        }
        return true;
    }

    Result<std::chrono::sys_seconds> BinaryStorage::saveFile(std::string_view fileName,
                                                             std::span<const std::uint8_t> data) {
        std::error_code error;
        fs::create_directories(folder_, error);
        if (error || !writeAtomic(folder_ / fileName, data)) {
            return Result<std::chrono::sys_seconds>::failure(ErrorCode::StorageError, storageErrorMessage(fileName));
        }
        return Result<std::chrono::sys_seconds>::success(clock_());
    }
}
