#include <chrono>
#include <string>

#include <QInputMethodEvent>
#include <QLabel>
#include <QLineEdit>
#include <QObject>
#include <QPushButton>
#include <QSpinBox>
#include <QtTest>

#include "MemoryStorage.hpp"
#include "TestRuns.hpp"
#include "bib/Book.hpp"
#include "bib/LibraryService.hpp"
#include "bib/app/BookDialog.hpp"
#include "bib/app/StringConversion.hpp"

using bib::app::BookDialog;

namespace {
    constexpr int currentYear = 2026;

    std::chrono::sys_seconds fixedTime() {
        return std::chrono::sys_days(std::chrono::year(currentYear) / 12 / 21);
    }

    struct Library {
        bib::MemoryStorage storage{fixedTime};
        bib::LibraryService service{storage, fixedTime};
    };

    bib::Book process() {
        return {1042, "9783150096765", "Der Process", "Franz Kafka", 1925};
    }

    QLineEdit& textField(const BookDialog& dialog, const QString& name) {
        return *dialog.findChild<QLineEdit*>(name);
    }

    QSpinBox& yearField(const BookDialog& dialog) {
        return *dialog.findChild<QSpinBox*>("year");
    }

    // Leer, solange das Feld nicht als fehlerhaft markiert ist.
    QString shownError(const BookDialog& dialog, const QString& name) {
        const auto* label = dialog.findChild<QLabel*>(name + "Error");
        return label->isHidden() ? QString() : label->text();
    }

    bool isMarked(const BookDialog& dialog, const QString& name) {
        return dialog.findChild<QWidget*>(name)->property("invalid").toBool();
    }

    QPushButton& saveButton(const BookDialog& dialog) {
        return *dialog.findChild<QPushButton*>("save");
    }

    void replaceText(QLineEdit& field, const QString& text) {
        field.selectAll();
        QTest::keyClick(&field, Qt::Key_Delete);
        QTest::keyClicks(&field, text);
    }

    // keyClicks kennt keine Umlaute. So kommt Text an, den eine Eingabemethode liefert.
    void enterText(QLineEdit& field, const QString& text) {
        QInputMethodEvent event;
        event.setCommitString(text);
        QCoreApplication::sendEvent(&field, &event);
    }

    void fillWithValidBook(const BookDialog& dialog) {
        replaceText(textField(dialog, "title"), "Der Process");
        replaceText(textField(dialog, "author"), "Franz Kafka");
        replaceText(textField(dialog, "isbn"), "978-3-15-009676-5");
        yearField(dialog).setValue(1925);
    }
}

class BookDialogTest : public QObject {
    Q_OBJECT

private slots:
    // 4.1 Felder

    void yearHasLimits() {
        const Library library;
        const BookDialog dialog(library.service, currentYear);
        QSpinBox& year = yearField(dialog);

        year.setValue(1449);
        QCOMPARE(year.value(), 1450);
        year.setValue(2027);
        QCOMPARE(year.value(), 2026);
    }

    void yearAcceptsOnlyPossibleDigits() {
        const Library library;
        const BookDialog dialog(library.service, currentYear);
        QSpinBox& year = yearField(dialog);

        year.selectAll();
        QTest::keyClicks(&year, "2925");
        QCOMPARE(year.cleanText(), "292");
    }

    void isbnAcceptsOnlyItsCharacters() {
        const Library library;
        const BookDialog dialog(library.service, currentYear);
        QLineEdit& isbn = textField(dialog, "isbn");

        QTest::keyClicks(&isbn, "3a-1 5X");
        QCOMPARE(isbn.text(), "3-15X");
    }

    void isbnStopsAfter17Characters() {
        const Library library;
        const BookDialog dialog(library.service, currentYear);
        QLineEdit& isbn = textField(dialog, "isbn");

        QTest::keyClicks(&isbn, "978-3-15-009676-51");
        QCOMPARE(isbn.text(), "978-3-15-009676-5");
    }

    void textFieldsStopAtMaximumLength() {
        const Library library;
        const BookDialog dialog(library.service, currentYear);

        QTest::keyClicks(&textField(dialog, "title"), QString(201, 'a'));
        QCOMPARE(textField(dialog, "title").text().size(), 200);
        QTest::keyClicks(&textField(dialog, "author"), QString(101, 'a'));
        QCOMPARE(textField(dialog, "author").text().size(), 100);
    }

    // Ein Emoji zählt für Qt doppelt. Beim Öffnen darf davon nichts verloren gehen.
    void keepsLongStoredTitle() {
        std::string title;
        for (int count = 0; count < 150; ++count) {
            title += "📚";
        }
        const Library library;
        const BookDialog dialog(library.service, currentYear, bib::Book(1, "9783150096765", title, "Anna", 2020));
        QCOMPARE(dialog.input().title, title);
    }

    void idCannotBeChanged() {
        const Library library;
        const BookDialog dialog(library.service, currentYear, process());
        QLineEdit& id = textField(dialog, "id");

        QTest::keyClicks(&id, "9");
        QCOMPARE(id.text(), "B-01042");
        QVERIFY(id.isReadOnly());
    }

    void newBookHasNoIdYet() {
        const Library library;
        const BookDialog dialog(library.service, currentYear);
        QCOMPARE(textField(dialog, "id").text(), "Wird automatisch vergeben.");
        QCOMPARE(dialog.windowTitle(), "Neues Buch");
    }

    // 4.3 Prüfung

    void newDialogIsLockedButShowsNoErrors() {
        const Library library;
        const BookDialog dialog(library.service, currentYear);
        QVERIFY(!saveButton(dialog).isEnabled());
        for (const QString name : {"title", "author", "isbn", "year"}) {
            QCOMPARE(shownError(dialog, name), QString());
            QVERIFY(!isMarked(dialog, name));
        }
    }

    void validInputUnlocksSave() {
        const Library library;
        const BookDialog dialog(library.service, currentYear);
        fillWithValidBook(dialog);
        QVERIFY(saveButton(dialog).isEnabled());
        QCOMPARE(shownError(dialog, "isbn"), QString());
    }

    void invalidInputLocksSaveAgain() {
        const Library library;
        const BookDialog dialog(library.service, currentYear);
        fillWithValidBook(dialog);
        replaceText(textField(dialog, "title"), "");
        QVERIFY(!saveButton(dialog).isEnabled());
        QCOMPARE(shownError(dialog, "title"), "Bitte geben Sie einen Titel ein.");
    }

    void marksEveryInvalidField() {
        const Library library;
        const BookDialog dialog(library.service, currentYear, process());

        replaceText(textField(dialog, "author"), "  ");
        replaceText(textField(dialog, "isbn"), "978-3-15-009676-8");

        QVERIFY(isMarked(dialog, "author"));
        QCOMPARE(shownError(dialog, "author"), "Bitte geben Sie einen Autor ein.");
        QVERIFY(isMarked(dialog, "isbn"));
        QCOMPARE(shownError(dialog, "isbn"), "Diese ISBN ist ungültig. Bitte prüfen Sie die Eingabe.");
        QVERIFY(!isMarked(dialog, "title"));
    }

    void correctedFieldIsNoLongerMarked() {
        const Library library;
        const BookDialog dialog(library.service, currentYear, process());
        replaceText(textField(dialog, "title"), "");
        QVERIFY(isMarked(dialog, "title"));

        QTest::keyClicks(&textField(dialog, "title"), "M");
        QVERIFY(!isMarked(dialog, "title"));
        QCOMPARE(shownError(dialog, "title"), QString());
        QVERIFY(saveButton(dialog).isEnabled());
    }

    // Sonst bliebe "Speichern" gesperrt, ohne dass jemand den Grund sieht.
    void leavingEmptyFieldMarksIt() {
        const Library library;
        BookDialog dialog(library.service, currentYear);
        dialog.show();
        QVERIFY(QTest::qWaitForWindowActive(&dialog));
        QVERIFY(textField(dialog, "title").hasFocus());

        QTest::keyClick(&dialog, Qt::Key_Tab);
        QVERIFY(textField(dialog, "author").hasFocus());
        QCOMPARE(shownError(dialog, "title"), "Bitte geben Sie einen Titel ein.");
        QCOMPARE(shownError(dialog, "author"), QString());
    }

    // Mit dem Wert statt dem Text bliebe unbemerkt das alte Jahr gültig.
    void unfinishedYearLocksSave() {
        const Library library;
        const BookDialog dialog(library.service, currentYear, process());
        QSpinBox& year = yearField(dialog);

        year.selectAll();
        QTest::keyClicks(&year, "19");
        QVERIFY(!saveButton(dialog).isEnabled());
        QCOMPARE(shownError(dialog, "year"), "Das Erscheinungsjahr muss zwischen 1450 und 2026 liegen.");

        QTest::keyClicks(&year, "71");
        QVERIFY(saveButton(dialog).isEnabled());
        QCOMPARE(dialog.input().year, "1971");
    }

    // Qt stellt beim Verlassen das letzte gültige Jahr wieder her, dann ist auch der Fehler hinfällig.
    void leavingUnfinishedYearRestoresLastOne() {
        const Library library;
        BookDialog dialog(library.service, currentYear, process());
        dialog.show();
        QVERIFY(QTest::qWaitForWindowActive(&dialog));
        QSpinBox& year = yearField(dialog);
        year.setFocus();
        year.selectAll();
        QTest::keyClicks(&year, "19");

        textField(dialog, "title").setFocus();
        QCOMPARE(dialog.input().year, "1925");
        QCOMPARE(shownError(dialog, "year"), QString());
        QVERIFY(saveButton(dialog).isEnabled());
    }

    void markInvalidShowsMessageAndLocksSave() {
        const Library library;
        BookDialog dialog(library.service, currentYear, process());
        dialog.markInvalid("isbn", "Meldung");
        QVERIFY(isMarked(dialog, "isbn"));
        QCOMPARE(shownError(dialog, "isbn"), "Meldung");
        QVERIFY(!saveButton(dialog).isEnabled());
    }

    void errorMessagesAreNotCutOff() {
        const Library library;
        BookDialog dialog(library.service, currentYear, process());
        dialog.show();
        dialog.markInvalid("isbn", "Die ISBN darf nur Ziffern und Bindestriche enthalten, "
                                   "ein ‚X‘ nur als letzte Stelle einer ISBN-10.");
        dialog.markInvalid("year", "Das Erscheinungsjahr muss zwischen 1450 und 2026 liegen.");
        QCoreApplication::processEvents();

        for (const QString name : {"isbnError", "yearError"}) {
            const auto* label = dialog.findChild<QLabel*>(name);
            QCOMPARE_GE(label->height(), label->heightForWidth(label->width()));
        }
        // Beide Meldungen nutzen die ganze Breite, auch unter dem schmalen Jahresfeld.
        QCOMPARE(dialog.findChild<QLabel*>("yearError")->width(), textField(dialog, "isbn").width());
    }

    void showsStoredBook() {
        const Library library;
        const BookDialog dialog(library.service, currentYear, process());
        QCOMPARE(dialog.windowTitle(), "Buch bearbeiten – B-01042");
        QCOMPARE(textField(dialog, "title").text(), "Der Process");
        QCOMPARE(textField(dialog, "author").text(), "Franz Kafka");
        QCOMPARE(textField(dialog, "isbn").text(), "9783150096765");
        QCOMPARE(yearField(dialog).value(), 1925);
        QVERIFY(saveButton(dialog).isEnabled());
    }

    void inputReturnsEnteredText() {
        const Library library;
        const BookDialog dialog(library.service, currentYear);
        fillWithValidBook(dialog);
        textField(dialog, "title").selectAll();
        enterText(textField(dialog, "title"), "Märchen");

        const bib::BookInput input = dialog.input();
        QCOMPARE(input.title, "Märchen");
        QCOMPARE(input.author, "Franz Kafka");
        QCOMPARE(input.isbn, "978-3-15-009676-5");
        QCOMPARE(input.year, "1925");
    }

    void saveAcceptsAndCancelRejects() {
        const Library library;
        BookDialog dialog(library.service, currentYear, process());
        dialog.show();
        saveButton(dialog).click();
        QCOMPARE(dialog.result(), static_cast<int>(QDialog::Accepted));

        dialog.show();
        dialog.findChild<QPushButton*>("cancel")->click();
        QCOMPARE(dialog.result(), static_cast<int>(QDialog::Rejected));
    }
};

int runBookDialogTest(const QStringList& arguments) {
    BookDialogTest test;
    return QTest::qExec(&test, arguments);
}

#include "BookDialogTest.moc"
