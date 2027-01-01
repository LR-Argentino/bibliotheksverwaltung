#include "bib/BinaryStorage.hpp"

#include <algorithm>
#include <fstream>
#include <ios>
#include <iterator>
#include <system_error>
#include <utility>

#include "bib/BinaryReader.hpp"
#include "bib/ErrorCode.hpp"
#include "bib/FileFormat.hpp"
#include "bib/Messages.hpp"
#include "bib/StoredList.hpp"

namespace bib {
    namespace fs = std::filesystem;

    namespace {
        constexpr std::string_view booksFileName = "buecher.dat";
        constexpr std::string_view membersFileName = "ausleihende.dat";
        constexpr std::string_view transactionsFileName = "vorgaenge.dat";

        template <typename T>
        Result<StoredList<T>> loadFile(const fs::path& folder, std::string_view fileName,
                                       Result<StoredList<T>> (*decode)(std::string_view,
                                                                       std::span<const std::uint8_t>)) {
            const fs::path file = folder / fileName;
            std::error_code error;
            if (fs::status(file, error).type() == fs::file_type::not_found) {
                return Result<StoredList<T>>::success({});
            }

            // Lässt sich die Datei nicht lesen, bleibt bytes leer und gilt als beschädigt.
            std::ifstream in(file, std::ios::binary);
            const std::vector<std::uint8_t> bytes{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
            return decode(fileName, bytes);
        }

        // Die jüngste Änderungszeit der drei Dateien. Fehlende Dateien zählen nicht mit.
        std::optional<std::chrono::sys_seconds> latestModification(const fs::path& folder) {
            std::optional<std::chrono::sys_seconds> latest;
            for (const std::string_view fileName : {booksFileName, membersFileName, transactionsFileName}) {
                std::error_code error;
                const fs::file_time_type modified = fs::last_write_time(folder / fileName, error);
                if (!error) {
                    const auto time = std::chrono::floor<std::chrono::seconds>(
                        std::chrono::file_clock::to_sys(modified));
                    latest = latest ? std::max(*latest, time) : time;
                }
            }
            return latest;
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
        const auto books = loadFile(folder_, booksFileName, decodeBooks);
        if (!books.ok()) {
            return Result<LibraryData>::failure(books.code(), books.message());
        }
        const auto members = loadFile(folder_, membersFileName, decodeMembers);
        if (!members.ok()) {
            return Result<LibraryData>::failure(members.code(), members.message());
        }
        const auto transactions = loadFile(folder_, transactionsFileName, decodeTransactions);
        if (!transactions.ok()) {
            return Result<LibraryData>::failure(transactions.code(), transactions.message());
        }

        return Result<LibraryData>::success({
            .books = *books.value(),
            .members = *members.value(),
            .transactions = *transactions.value(),
            .lastSaved = latestModification(folder_),
        });
    }

    Result<std::chrono::sys_seconds> BinaryStorage::saveBooks(const std::vector<Book>& books, std::uint32_t nextId) {
        return saveFile(booksFileName, encodeBooks(books, nextId));
    }

    Result<std::chrono::sys_seconds> BinaryStorage::saveMembers(const std::vector<Member>& members,
                                                                std::uint32_t nextId) {
        return saveFile(membersFileName, encodeMembers(members, nextId));
    }

    Result<std::chrono::sys_seconds> BinaryStorage::saveTransactions(const std::vector<Transaction>& transactions,
                                                                     std::uint32_t nextId) {
        return saveFile(transactionsFileName, encodeTransactions(transactions, nextId));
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
        // Vor dem Schreiben: Scheitert die Uhr, ist die Datei noch unverändert.
        const std::chrono::sys_seconds now = clock_();
        std::error_code error;
        fs::create_directories(folder_, error);
        if (error || !writeAtomic(folder_ / fileName, data)) {
            return Result<std::chrono::sys_seconds>::failure(ErrorCode::StorageError, storageErrorMessage(fileName));
        }
        return Result<std::chrono::sys_seconds>::success(now);
    }
}
