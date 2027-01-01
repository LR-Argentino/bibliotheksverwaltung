#include <gtest/gtest.h>

#include <chrono>
#include <cstddef>
#include <filesystem>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <system_error>

#include "TestFiles.hpp"
#include "bib/BinaryReader.hpp"
#include "bib/BinaryStorage.hpp"
#include "bib/BinaryWriter.hpp"
#include "bib/Book.hpp"
#include "bib/Crc32.hpp"
#include "bib/ErrorCode.hpp"
#include "bib/FileHeader.hpp"
#include "bib/IStorage.hpp"
#include "bib/Member.hpp"
#include "bib/Messages.hpp"
#include "bib/Transaction.hpp"

namespace fs = std::filesystem;

namespace {
    using bib::test::Bytes;
    using bib::test::readBytes;
    using bib::test::writeBytes;

    constexpr std::size_t checksumSize = 4;
    constexpr std::chrono::sys_seconds fixedTime{std::chrono::seconds{86400}};

    std::chrono::sys_seconds fixedClock() {
        return fixedTime;
    }

    class BinaryStorageTest : public bib::test::TemporaryFolderTest {
    protected:
        void TearDown() override {
            std::error_code ignored;
            // Windows löscht keine schreibgeschützten Dateien.
            fs::permissions(books_, fs::perms::owner_write, fs::perm_options::add, ignored);
            TemporaryFolderTest::TearDown();
        }

        // Gibt es anfangs noch nicht, der Speicher legt ihn an.
        const fs::path folder_ = root_ / "daten";
        const fs::path books_ = folder_ / "buecher.dat";
        const fs::path booksTemporary_ = folder_ / "buecher.dat.tmp";
        const fs::path members_ = folder_ / "ausleihende.dat";
        const fs::path transactions_ = folder_ / "vorgaenge.dat";

        bib::BinaryStorage storage_{folder_, fixedClock};
        const bib::Book momo_{1, "9783161484100", "Momo", "Michael Ende", 1973};
        const bib::Book emil_{2, "9783161484100", "Emil", "Erich Kästner", 1929};
        const bib::Member erika_{42, "Erika", "Mustermann", "erika@example.org"};
        const bib::Transaction lending_{
            .id = 7,
            .type = bib::TransactionType::Lend,
            .bookId = 1,
            .memberId = 42,
            .timestamp = fixedTime,
            .bookTitle = "Momo",
            .memberName = "Erika Mustermann",
        };
    };
}

TEST_F(BinaryStorageTest, SavesEachStoreInItsOwnFile) {
    ASSERT_TRUE(storage_.saveBooks({momo_, emil_}, 3).ok());
    ASSERT_TRUE(storage_.saveMembers({erika_}, 43).ok());
    ASSERT_TRUE(storage_.saveTransactions({lending_}, 8).ok());

    const auto books = bib::BinaryStorage::readHeader(books_);
    ASSERT_TRUE(books.has_value());
    EXPECT_EQ(books->signature, bib::bookSignature);
    EXPECT_EQ(books->version, 1);
    EXPECT_EQ(books->nextId, 3u);
    EXPECT_EQ(books->count, 2u);

    const auto members = bib::BinaryStorage::readHeader(members_);
    ASSERT_TRUE(members.has_value());
    EXPECT_EQ(members->signature, bib::memberSignature);
    EXPECT_EQ(members->nextId, 43u);

    const auto transactions = bib::BinaryStorage::readHeader(transactions_);
    ASSERT_TRUE(transactions.has_value());
    EXPECT_EQ(transactions->signature, bib::transactionSignature);
    EXPECT_EQ(transactions->nextId, 8u);
}

TEST_F(BinaryStorageTest, EndsWithChecksumOfAllPreviousBytes) {
    ASSERT_TRUE(storage_.saveBooks({momo_}, 2).ok());

    const Bytes bytes = readBytes(books_);

    ASSERT_GT(bytes.size(), checksumSize);
    const auto content = std::span(bytes).first(bytes.size() - checksumSize);
    bib::BinaryReader checksum(std::span(bytes).last(checksumSize));
    EXPECT_EQ(checksum.readU32(), bib::crc32(content));
}

TEST_F(BinaryStorageTest, ReplacesOnlyAffectedFileAndReturnsTime) {
    ASSERT_TRUE(storage_.saveBooks({momo_}, 2).ok());
    ASSERT_TRUE(storage_.saveMembers({erika_}, 43).ok());
    const Bytes membersBefore = readBytes(members_);

    const auto result = storage_.saveBooks({momo_, emil_}, 3);

    EXPECT_EQ(result.value(), fixedTime);
    const auto header = bib::BinaryStorage::readHeader(books_);
    ASSERT_TRUE(header.has_value());
    EXPECT_EQ(header->count, 2u);
    EXPECT_EQ(readBytes(members_), membersBefore);
    EXPECT_FALSE(fs::exists(transactions_));
    EXPECT_FALSE(fs::exists(booksTemporary_));
}

TEST_F(BinaryStorageTest, KeepsOldFileWhenTemporaryFileCannotBeWritten) {
    ASSERT_TRUE(storage_.saveBooks({momo_}, 2).ok());
    const Bytes before = readBytes(books_);
    // Ein Ordner an dieser Stelle verhindert, dass die temporäre Datei entsteht.
    fs::create_directory(booksTemporary_);

    const auto result = storage_.saveBooks({momo_, emil_}, 3);

    EXPECT_EQ(result.code(), bib::ErrorCode::StorageError);
    EXPECT_EQ(result.message(), bib::storageErrorMessage("buecher.dat"));
    EXPECT_EQ(readBytes(books_), before);
}

TEST_F(BinaryStorageTest, DoesNotReplaceReadOnlyFile) {
    ASSERT_TRUE(storage_.saveBooks({momo_}, 2).ok());
    const Bytes before = readBytes(books_);
    constexpr auto allWrite = fs::perms::owner_write | fs::perms::group_write | fs::perms::others_write;
    fs::permissions(books_, allWrite, fs::perm_options::remove);

    const auto result = storage_.saveBooks({momo_, emil_}, 3);

    EXPECT_EQ(result.code(), bib::ErrorCode::StorageError);
    EXPECT_EQ(readBytes(books_), before);
    EXPECT_FALSE(fs::exists(booksTemporary_));
}

TEST_F(BinaryStorageTest, RemovesTemporaryFileWhenReplacingFails) {
    // Einen nicht leeren Ordner kann eine Datei nicht ersetzen.
    fs::create_directories(books_);
    writeBytes(books_ / "inhalt.txt", {'x'});

    const auto result = storage_.saveBooks({momo_}, 2);

    EXPECT_EQ(result.code(), bib::ErrorCode::StorageError);
    EXPECT_TRUE(fs::exists(books_ / "inhalt.txt"));
    EXPECT_FALSE(fs::exists(booksTemporary_));
}

TEST_F(BinaryStorageTest, ReportsErrorWhenFolderCannotBeCreated) {
    writeBytes(folder_, {'x'}); // eine Datei an der Stelle des Ordners

    EXPECT_EQ(storage_.saveBooks({momo_}, 2).code(), bib::ErrorCode::StorageError);
}

TEST_F(BinaryStorageTest, LoadsAllStores) {
    bib::IStorage& storage = storage_;
    bib::Book lent = momo_;
    lent.lendTo(42);
    ASSERT_TRUE(storage.saveBooks({lent, emil_}, 3).ok());
    ASSERT_TRUE(storage.saveMembers({erika_}, 43).ok());
    ASSERT_TRUE(storage.saveTransactions({lending_}, 8).ok());

    const auto result = bib::BinaryStorage(folder_, fixedClock).loadAll();

    ASSERT_TRUE(result.ok());
    const auto& books = result.value()->books;
    ASSERT_EQ(books.items.size(), 2u);
    EXPECT_EQ(books.items[0].title(), "Momo");
    EXPECT_EQ(books.items[0].borrowerId(), 42u);
    EXPECT_EQ(books.items[0].searchKey(), momo_.searchKey());
    EXPECT_EQ(books.items[1].author(), "Erich Kästner");
    EXPECT_EQ(books.nextId, 3u);

    const auto& members = result.value()->members;
    ASSERT_EQ(members.items.size(), 1u);
    EXPECT_EQ(members.items[0].email(), "erika@example.org");
    EXPECT_EQ(members.nextId, 43u);

    const auto& transactions = result.value()->transactions;
    ASSERT_EQ(transactions.items.size(), 1u);
    EXPECT_EQ(transactions.items[0].timestamp, fixedTime);
    EXPECT_EQ(transactions.nextId, 8u);
}

TEST_F(BinaryStorageTest, LoadsNothingBeforeFirstSave) {
    const auto result = storage_.loadAll();

    ASSERT_TRUE(result.ok());
    EXPECT_TRUE(result.value()->books.items.empty());
    EXPECT_EQ(result.value()->books.nextId, 1u);
    EXPECT_TRUE(result.value()->members.items.empty());
    EXPECT_TRUE(result.value()->transactions.items.empty());
    EXPECT_EQ(result.value()->lastSaved, std::nullopt);
    EXPECT_FALSE(fs::exists(folder_));
}

TEST_F(BinaryStorageTest, LoadsLatestModificationTimeOfFiles) {
    ASSERT_TRUE(storage_.saveBooks({momo_}, 2).ok());
    ASSERT_TRUE(storage_.saveMembers({erika_}, 43).ok());
    const auto fileTime = [](std::chrono::sys_seconds time) { return std::chrono::file_clock::from_sys(time); };
    fs::last_write_time(books_, fileTime(fixedTime + std::chrono::hours(1)));
    fs::last_write_time(members_, fileTime(fixedTime));

    const auto result = storage_.loadAll();

    ASSERT_TRUE(result.ok());
    EXPECT_EQ(result.value()->lastSaved, fixedTime + std::chrono::hours(1));
}

TEST_F(BinaryStorageTest, TreatsSingleMissingFileAsEmpty) {
    ASSERT_TRUE(storage_.saveBooks({momo_}, 2).ok());

    const auto result = storage_.loadAll();

    ASSERT_TRUE(result.ok());
    EXPECT_EQ(result.value()->books.items.size(), 1u);
    EXPECT_TRUE(result.value()->members.items.empty());
    EXPECT_EQ(result.value()->members.nextId, 1u);
}

TEST_F(BinaryStorageTest, WorksInFolderWithUmlauts) {
    const fs::path folder = root_ / fs::path(u8"Jürgen") / "daten";
    bib::BinaryStorage storage(folder, fixedClock);

    ASSERT_TRUE(storage.saveBooks({momo_}, 2).ok());
    const auto result = storage.loadAll();

    EXPECT_TRUE(fs::exists(folder / "buecher.dat"));
    ASSERT_TRUE(result.ok());
    EXPECT_EQ(result.value()->books.items.size(), 1u);
}

namespace {
    // Kennung 0–3, Version 4–5, nächste ID 6–9, Anzahl 10–13, dann id 14–17 und Textlänge ab 18.
    constexpr std::size_t versionOffset = 4;
    constexpr std::size_t firstTextLengthOffset = 18;

    // Ersetzt die Prüfsumme, damit eine andere Prüfung den Fehler finden muss.
    Bytes withValidChecksum(Bytes bytes) {
        bytes.resize(bytes.size() - checksumSize);
        bib::BinaryWriter checksum;
        checksum.writeU32(bib::crc32(bytes));
        bytes.insert(bytes.end(), checksum.bytes().begin(), checksum.bytes().end());
        return bytes;
    }

    class CorruptFileTest : public BinaryStorageTest {
    protected:
        void SetUp() override {
            BinaryStorageTest::SetUp();
            ASSERT_TRUE(storage_.saveBooks({momo_}, 2).ok());
            ASSERT_TRUE(storage_.saveMembers({erika_}, 43).ok());
            ASSERT_TRUE(storage_.saveTransactions({lending_}, 8).ok());
        }

        void expectCorrupt(const fs::path& file, const Bytes& bytes, const std::string& message) {
            ASSERT_NO_FATAL_FAILURE(writeBytes(file, bytes));

            const auto result = storage_.loadAll();

            EXPECT_EQ(result.code(), bib::ErrorCode::CorruptFile);
            EXPECT_EQ(result.message(), message);
            EXPECT_EQ(readBytes(file), bytes);
        }

        const std::string booksMessage_ = bib::corruptFileMessage("buecher.dat");
    };
}

TEST_F(CorruptFileTest, RejectsWrongSignature) {
    Bytes bytes = readBytes(books_);
    bytes[3] = 'M';

    expectCorrupt(books_, withValidChecksum(bytes), booksMessage_);
}

TEST_F(CorruptFileTest, NamesUnknownVersion) {
    Bytes bytes = readBytes(books_);
    bytes[versionOffset] = 2;

    // Ohne passende Prüfsumme: Die Version wird vorher geprüft.
    expectCorrupt(books_, bytes, bib::unknownVersionMessage("buecher.dat", 2, 1));
}

TEST_F(CorruptFileTest, RejectsTooLargeTextLength) {
    Bytes bytes = readBytes(books_);
    for (std::size_t i = 0; i < 4; ++i) {
        bytes[firstTextLengthOffset + i] = 0xFF;
    }

    expectCorrupt(books_, withValidChecksum(bytes), booksMessage_);
}

TEST_F(CorruptFileTest, RejectsWrongChecksum) {
    Bytes bytes = readBytes(books_);
    bytes.back() ^= 1;

    expectCorrupt(books_, bytes, booksMessage_);
}

TEST_F(CorruptFileTest, DetectsSingleChangedLetter) {
    Bytes bytes = readBytes(books_);
    bytes[firstTextLengthOffset + 4] ^= 1; // erstes Zeichen der ISBN

    expectCorrupt(books_, bytes, booksMessage_);
}

TEST_F(CorruptFileTest, RejectsEmptyAndTruncatedFile) {
    const Bytes bytes = readBytes(books_);

    for (std::size_t size = 0; size < bytes.size(); ++size) {
        SCOPED_TRACE(size);
        expectCorrupt(books_, Bytes(bytes.begin(), bytes.begin() + static_cast<std::ptrdiff_t>(size)), booksMessage_);
    }
}

TEST_F(CorruptFileTest, RejectsBytesAfterLastRecord) {
    Bytes bytes = readBytes(books_);
    bytes.insert(bytes.end() - checksumSize, 0x00);

    expectCorrupt(books_, withValidChecksum(bytes), booksMessage_);
}

TEST_F(CorruptFileTest, NamesAffectedFile) {
    const Bytes membersBefore = readBytes(members_);
    Bytes members = membersBefore;
    members.back() ^= 1;
    expectCorrupt(members_, members, bib::corruptFileMessage("ausleihende.dat"));
    ASSERT_NO_FATAL_FAILURE(writeBytes(members_, membersBefore));

    Bytes transactions = readBytes(transactions_);
    transactions.back() ^= 1;
    expectCorrupt(transactions_, transactions, bib::corruptFileMessage("vorgaenge.dat"));
}

TEST_F(BinaryStorageTest, KeepsOldFileWhenClockThrows) {
    ASSERT_TRUE(storage_.saveBooks({momo_}, 2).ok());
    const Bytes before = readBytes(books_);
    bib::BinaryStorage storage(folder_, []() -> std::chrono::sys_seconds { throw std::runtime_error("unerwartet"); });

    EXPECT_THROW(storage.saveBooks({momo_, emil_}, 3), std::runtime_error);

    EXPECT_EQ(readBytes(books_), before);
}
