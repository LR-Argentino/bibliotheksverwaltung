#include <chrono>

#include <QByteArray>
#include <QDateTime>
#include <QFile>
#include <QObject>
#include <QtTest>

#include "DialogRobot.hpp"
#include "ScenarioProgram.hpp"
#include "TestRuns.hpp"
#include "ViewHelpers.hpp"

namespace {
    QByteArray readFile(const QString& path) {
        QFile file(path);
        return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
    }

    bool writeFile(const QString& path, const QByteArray& content) {
        QFile file(path);
        return file.open(QIODevice::WriteOnly) && file.write(content) == content.size();
    }

    // Die Änderungszeit setzt sonst das Betriebssystem mit der echten Uhr.
    bool setModified(const QString& path, const QDateTime& time) {
        QFile file(path);
        return file.open(QIODevice::ReadWrite) && file.setFileTime(time, QFileDevice::FileModificationTime);
    }
}

// Szenarien E11 und E12: Neustart und beschädigte Datei.
class PersistenceScenarioTest : public QObject {
    Q_OBJECT

private slots:
    void e11KeepsChangesAfterRestart() {
        ScenarioProgram program;
        QVERIFY(program.prepare({{"9783150096765", "Der Process", "Franz Kafka", "1925"}},
                                {{"Lena", "Hoffmann", "lena.h@example.de"}}));
        QVERIFY(program.start());
        program.advanceClock(std::chrono::minutes(5));

        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            fill(dialog, "firstName", "Tom");
            fill(dialog, "lastName", "Yilmaz");
            fill(dialog, "email", "tom.yilmaz@example.de");
            clickButton(dialog, "Speichern");
        });
        clickButtonOf(program.openMembers(), "add");
        const auto& books = program.openBooks();
        clickRow(books, 0);
        robot.expect([](QDialog& dialog) {
            fill(dialog, "title", "Der Prozess");
            clickButton(dialog, "Speichern");
        });
        clickButtonOf(books, "edit");
        const auto& loans = program.openLoans();
        fill(loans, "lendMemberId", "A-0002");
        fill(loans, "lendBookId", "B-00001");
        clickButtonOf(loans, "lend");
        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(program.statusText(), "Gespeichert: 21.12.2026, 14:33");

        program.close();
        // Nach einem Neustart zählt die jüngste Änderungszeit der Dateien (OE-2.12), nicht die Uhr.
        const QDateTime saved(QDate(2026, 12, 21), QTime(14, 33));
        QVERIFY(setModified(program.filePath("ausleihende.dat"), saved.addSecs(-60)));
        QVERIFY(setModified(program.filePath("buecher.dat"), saved));
        QVERIFY(setModified(program.filePath("vorgaenge.dat"), saved));
        program.advanceClock(std::chrono::hours(1));
        QVERIFY(program.start());

        QCOMPARE(program.statusText(), "Gespeichert: 21.12.2026, 14:33");
        QCOMPARE(tableOf(program.openBooks()).model()->rowCount(), 1);
        QCOMPARE(shownRow(program.openBooks(), 0),
                 QStringList({"B-00001", "Der Prozess", "Franz Kafka", "9783150096765", "1925", "Ausgeliehen"}));
        QCOMPARE(tableOf(program.openMembers()).model()->rowCount(), 2);
        QCOMPARE(shownRow(program.openMembers(), 1), QStringList({"A-0002", "Tom Yilmaz", "tom.yilmaz@example.de"}));
        QCOMPARE(tableOf(program.openLoans()).model()->rowCount(), 1);
        QCOMPARE(shownRow(program.openLoans(), 0),
                 QStringList({"14:33", "Ausleihe", "Der Prozess · B-00001", "Tom Yilmaz (A-0002)"}));
    }

    void e12StopsWithDamagedFile() {
        ScenarioProgram program;
        QVERIFY(program.prepare({{"9783522202107", "Momo", "Michael Ende", "1973"}}, {}));
        const QString path = program.filePath("buecher.dat");
        QByteArray damaged = readFile(path);
        const qsizetype title = damaged.indexOf("Momo");
        QVERIFY(title >= 0);
        damaged[title] = 'N';
        QVERIFY(writeFile(path, damaged));

        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            QCOMPARE(dynamic_cast<QMessageBox&>(dialog).text(),
                     "Die Datei buecher.dat ist beschädigt oder hat ein unbekanntes Format. "
                     "Das Programm wird beendet, die Datei bleibt unverändert.");
            clickButton(dialog, "Beenden");
        });

        // Bei false beendet sich main(), ohne ein Fenster zu öffnen (OE-5.3).
        QVERIFY(!program.start());
        QVERIFY(!program.hasWindow());
        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(readFile(path), damaged);
    }
};

int runPersistenceScenarioTest(const QStringList& arguments) {
    PersistenceScenarioTest test;
    return QTest::qExec(&test, arguments);
}

#include "PersistenceScenarioTest.moc"
