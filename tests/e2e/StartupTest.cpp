#include <chrono>

#include <QAbstractButton>
#include <QApplication>
#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QMessageBox>
#include <QObject>
#include <QTemporaryDir>
#include <QTimer>
#include <QtTest>

#include "TestRuns.hpp"
#include "bib/BinaryStorage.hpp"
#include "bib/LibraryService.hpp"
#include "bib/app/Startup.hpp"

namespace {
    const QByteArray garbage = "Das ist keine Buchliste.";

    std::chrono::sys_seconds fixedTime() {
        return std::chrono::sys_seconds(std::chrono::seconds(1'800'000'000));
    }

    void writeFile(const QString& path, const QByteArray& content) {
        QFile file(path);
        QVERIFY(file.open(QIODevice::WriteOnly));
        QCOMPARE(file.write(content), content.size());
    }

    QByteArray readFile(const QString& path) {
        QFile file(path);
        return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
    }

    // Was im Dialog stand, bevor der Test ihn geschlossen hat.
    struct SeenDialog {
        int count = 0;
        QString text;
        QStringList buttons;
    };

    // Ein modaler Dialog hält den Test an. Deshalb läuft das hier erst, wenn der Dialog offen ist.
    void clickOnlyButtonOfNextDialog(SeenDialog& seen) {
        QTimer::singleShot(0, qApp, [&seen] {
            auto* dialog = qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
            if (dialog == nullptr) {
                return;
            }
            ++seen.count;
            seen.text = dialog->text();
            for (const QAbstractButton* button : dialog->buttons()) {
                seen.buttons << button->text();
            }
            dialog->buttons().constFirst()->click();
        });
    }
}

class StartupTest : public QObject {
    Q_OBJECT

private slots:
    void startsWithoutFiles() {
        const QTemporaryDir folder;
        bib::BinaryStorage storage(QDir(folder.path()).filesystemPath(), fixedTime);
        bib::LibraryService service(storage, fixedTime);

        SeenDialog seen;
        clickOnlyButtonOfNextDialog(seen);
        QVERIFY(bib::app::loadLibrary(service));
        QCoreApplication::processEvents();
        QCOMPARE(seen.count, 0);
    }

    void stopsWithCorruptFile() {
        const QTemporaryDir folder;
        const QString path = folder.filePath("buecher.dat");
        writeFile(path, garbage);
        bib::BinaryStorage storage(QDir(folder.path()).filesystemPath(), fixedTime);
        bib::LibraryService service(storage, fixedTime);

        SeenDialog seen;
        clickOnlyButtonOfNextDialog(seen);
        QVERIFY(!bib::app::loadLibrary(service));

        QCOMPARE(seen.count, 1);
        QCOMPARE(seen.text, "Die Datei buecher.dat ist beschädigt oder hat ein unbekanntes Format. "
                            "Das Programm wird beendet, die Datei bleibt unverändert.");
        QCOMPARE(seen.buttons, QStringList({"Beenden"}));
        QCOMPARE(readFile(path), garbage);
        QCOMPARE(QDir(folder.path()).entryList(QDir::Files), QStringList({"buecher.dat"}));
    }

    void dataFolderIsNamedDaten() {
        const auto folder = bib::app::dataFolder();
        QVERIFY(folder.is_absolute());
        QCOMPARE(folder.filename().string(), std::string("daten"));
    }
};

int runStartupTest(const QStringList& arguments) {
    StartupTest test;
    return QTest::qExec(&test, arguments);
}

#include "StartupTest.moc"
