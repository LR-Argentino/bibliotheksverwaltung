#ifndef BIBLIOTHEKSVERWALTUNG_SCENARIOPROGRAM_HPP
#define BIBLIOTHEKSVERWALTUNG_SCENARIOPROGRAM_HPP

#include <chrono>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <vector>

#include <QDir>
#include <QLabel>
#include <QListWidget>
#include <QString>
#include <QTemporaryDir>
#include <QtTest>

#include "TestTime.hpp"
#include "bib/BinaryStorage.hpp"
#include "bib/BookInput.hpp"
#include "bib/Clock.hpp"
#include "bib/LibraryService.hpp"
#include "bib/MemberInput.hpp"
#include "bib/app/BookView.hpp"
#include "bib/app/LoanView.hpp"
#include "bib/app/MainWindow.hpp"
#include "bib/app/MemberView.hpp"
#include "bib/app/ReportView.hpp"
#include "bib/app/Startup.hpp"

// Das ganze Programm für die Szenarien E1 bis E13: Hauptfenster, LibraryService und echte Dateien in einem
// eigenen temporären Ordner. start() läuft ab wie main() in der App.
class ScenarioProgram {
public:
    struct Loan {
        std::uint32_t memberId;
        std::uint32_t bookId;
    };

    ScenarioProgram() = default;
    // clock_ verweist auf dieses Objekt.
    Q_DISABLE_COPY_MOVE(ScenarioProgram)

    // Legt vor dem Start einen Bestand in den Dateien an. Die IDs beginnen jeweils bei 1.
    bool prepare(const std::vector<bib::BookInput>& books, const std::vector<bib::MemberInput>& members,
                 const std::vector<Loan>& loans = {}) const {
        Session session(folderPath(), clock_);
        bool ok = session.service.load().ok();
        for (const bib::BookInput& book : books) {
            ok = ok && session.service.addBook(book).ok();
        }
        for (const bib::MemberInput& member : members) {
            ok = ok && session.service.addMember(member).ok();
        }
        for (const Loan& loan : loans) {
            ok = ok && session.service.lendBook(loan.memberId, loan.bookId).ok();
        }
        return ok;
    }

    // false, wenn eine Datei beschädigt ist. Dann entsteht wie in der App kein Fenster.
    bool start() {
        close();
        session_ = std::make_unique<Session>(folderPath(), clock_);
        if (!bib::app::loadLibrary(session_->service)) {
            return false;
        }
        window_ = std::make_unique<bib::app::MainWindow>(session_->service, clock_);
        window_->show();
        return true;
    }

    // Danach ist nur noch übrig, was in den Dateien steht.
    void close() {
        window_.reset();
        session_.reset();
    }

    bool hasWindow() const { return window_ != nullptr; }

    // Wechseln die Ansicht mit einem Klick in der Navigationsleiste.
    const bib::app::LoanView& openLoans() const { return open<bib::app::LoanView>("Ausleihe & Rückgabe"); }
    const bib::app::BookView& openBooks() const { return open<bib::app::BookView>("Bücher"); }
    const bib::app::MemberView& openMembers() const { return open<bib::app::MemberView>("Ausleihende"); }
    const bib::app::ReportView& openReport() const { return open<bib::app::ReportView>("Tagesbericht"); }

    QString statusText() const { return window_->findChild<QLabel*>("lastSaved")->text(); }

    QString filePath(const QString& name) const { return folder_.filePath(name); }

    void advanceClock(std::chrono::seconds duration) { now_ += duration; }

private:
    // Alles, was beim Beenden verloren geht.
    struct Session {
        Session(const std::filesystem::path& folder, const bib::Clock& clock)
            : storage(folder, clock), service(storage, clock) {}

        bib::BinaryStorage storage;
        bib::LibraryService service;
    };

    std::filesystem::path folderPath() const { return QDir(folder_.path()).filesystemPath(); }

    template <typename View>
    const View& open(const QString& title) const {
        auto* navigation = window_->findChild<QListWidget*>("navigation");
        const QListWidgetItem* entry = navigation->findItems(title, Qt::MatchExactly).constFirst();
        QTest::mouseClick(navigation->viewport(), Qt::LeftButton, Qt::NoModifier,
                          navigation->visualItemRect(entry).center());
        return *window_->findChild<View*>();
    }

    QTemporaryDir folder_;
    std::chrono::sys_seconds now_ = bib::test::localTime(2026, 12, 21, 14, 28, 0);
    bib::Clock clock_ = [this] { return now_; };
    std::unique_ptr<Session> session_;
    // Steht hinter session_ und wird deshalb zuerst zerstört: Das Fenster benutzt den Service.
    std::unique_ptr<bib::app::MainWindow> window_;
};

#endif //BIBLIOTHEKSVERWALTUNG_SCENARIOPROGRAM_HPP
