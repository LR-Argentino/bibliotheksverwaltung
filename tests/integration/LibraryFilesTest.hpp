#ifndef BIBLIOTHEKSVERWALTUNG_LIBRARYFILESTEST_HPP
#define BIBLIOTHEKSVERWALTUNG_LIBRARYFILESTEST_HPP

#include <chrono>
#include <cstdint>
#include <filesystem>

#include <gtest/gtest.h>

#include "TestFiles.hpp"
#include "TestTime.hpp"
#include "bib/BinaryStorage.hpp"
#include "bib/BookInput.hpp"
#include "bib/LibraryService.hpp"
#include "bib/MemberInput.hpp"

// Gemeinsame Grundlage der Integrationstests: LibraryService und BinaryStorage mit echten Dateien.
namespace bib::test {
    inline std::chrono::sys_seconds fixedClock() {
        return localTime(2026, 12, 29, 12, 0, 0);
    }

    // Ein Programmlauf. Ein zweites Objekt auf demselben Ordner entspricht einem Neustart.
    struct ProgramRun {
        explicit ProgramRun(const std::filesystem::path& folder) : storage(folder, fixedClock) {}

        BinaryStorage storage;
        LibraryService service{storage, fixedClock};
    };

    class LibraryFilesTest : public TemporaryFolderTest {
    protected:
        // Speichert Momo (1, ausgeliehen), Krabat (2, verfügbar), Erika (1) und einen Vorgang (1).
        // Mit ASSERT_NO_FATAL_FAILURE aufrufen.
        void saveSampleLibrary() {
            ProgramRun run(folder_);
            ASSERT_TRUE(run.service.addBook(momo_).ok());
            ASSERT_TRUE(run.service.addBook(krabat_).ok());
            ASSERT_TRUE(run.service.addMember(erika_).ok());
            ASSERT_TRUE(run.service.lendBook(erikaId, momoId).ok());
        }

        static constexpr std::uint32_t momoId = 1;
        static constexpr std::uint32_t krabatId = 2;
        static constexpr std::uint32_t erikaId = 1;
        static constexpr std::chrono::year_month_day today{
            std::chrono::year{2026}, std::chrono::month{12}, std::chrono::day{29}};

        // Gibt es anfangs noch nicht, der Speicher legt ihn an.
        const std::filesystem::path folder_ = root_ / "daten";
        const std::filesystem::path books_ = folder_ / "buecher.dat";
        const std::filesystem::path members_ = folder_ / "ausleihende.dat";
        const std::filesystem::path transactions_ = folder_ / "vorgaenge.dat";

        const BookInput momo_{.isbn = "9783161484100", .title = "Momo", .author = "Michael Ende", .year = "1973"};
        const BookInput krabat_{
            .isbn = "9783161484100", .title = "Krabat", .author = "Otfried Preußler", .year = "1971"};
        const MemberInput erika_{.firstName = "Erika", .lastName = "Mustermann", .email = "erika@example.org"};
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_LIBRARYFILESTEST_HPP
