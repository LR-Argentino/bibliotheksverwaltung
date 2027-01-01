#include <chrono>

#include <QInputMethodEvent>
#include <QLabel>
#include <QLineEdit>
#include <QObject>
#include <QPushButton>
#include <QtTest>

#include "MemoryStorage.hpp"
#include "TestRuns.hpp"
#include "bib/LibraryService.hpp"
#include "bib/Member.hpp"
#include "bib/app/MemberDialog.hpp"

using bib::app::MemberDialog;

namespace {
    std::chrono::sys_seconds fixedTime() {
        return std::chrono::sys_seconds(std::chrono::seconds(1'800'000'000));
    }

    struct Library {
        bib::MemoryStorage storage{fixedTime};
        bib::LibraryService service{storage, fixedTime};
    };

    bib::Member lena() {
        return {42, "Lena", "Hoffmann", "lena.h@example.de"};
    }

    QLineEdit& textField(const MemberDialog& dialog, const QString& name) {
        return *dialog.findChild<QLineEdit*>(name);
    }

    // keyClicks kennt keine Umlaute. So kommt Text an, den eine Eingabemethode liefert.
    void enterText(QLineEdit& field, const QString& text) {
        QInputMethodEvent event;
        event.setCommitString(text);
        QCoreApplication::sendEvent(&field, &event);
    }

    QString shownError(const MemberDialog& dialog, const QString& name) {
        const auto* label = dialog.findChild<QLabel*>(name + "Error");
        return label->isHidden() ? QString() : label->text();
    }

    bool canSave(const MemberDialog& dialog) {
        return dialog.findChild<QPushButton*>("save")->isEnabled();
    }
}

class MemberDialogTest : public QObject {
    Q_OBJECT

private slots:
    void newMemberStartsEmptyAndLocked() {
        const Library library;
        const MemberDialog dialog(library.service);
        QCOMPARE(dialog.windowTitle(), "Neue Person");
        QCOMPARE(textField(dialog, "id").text(), "Wird automatisch vergeben.");
        QCOMPARE(textField(dialog, "firstName").text(), QString());
        QCOMPARE(shownError(dialog, "firstName"), QString());
        QVERIFY(!canSave(dialog));
    }

    void createsInputFromFields() {
        const Library library;
        const MemberDialog dialog(library.service);
        enterText(textField(dialog, "firstName"), "Jürgen");
        enterText(textField(dialog, "lastName"), "Groß");
        QVERIFY(!canSave(dialog));
        QTest::keyClicks(&textField(dialog, "email"), "j.gross@example.de");
        QVERIFY(canSave(dialog));

        const bib::MemberInput input = dialog.input();
        QCOMPARE(input.firstName, "Jürgen");
        QCOMPARE(input.lastName, "Groß");
        QCOMPARE(input.email, "j.gross@example.de");
    }

    void showsStoredMember() {
        const Library library;
        const MemberDialog dialog(library.service, lena());
        QCOMPARE(dialog.windowTitle(), "Person bearbeiten – A-0042");
        QCOMPARE(textField(dialog, "id").text(), "A-0042");
        QVERIFY(textField(dialog, "id").isReadOnly());
        QCOMPARE(textField(dialog, "firstName").text(), "Lena");
        QCOMPARE(textField(dialog, "lastName").text(), "Hoffmann");
        QCOMPARE(textField(dialog, "email").text(), "lena.h@example.de");
        QVERIFY(canSave(dialog));
    }

    void checksEveryChange() {
        const Library library;
        const MemberDialog dialog(library.service, lena());
        QLineEdit& email = textField(dialog, "email");
        email.selectAll();
        QTest::keyClicks(&email, "lena.h.example.de");

        QVERIFY(!canSave(dialog));
        QVERIFY(email.property("invalid").toBool());
        QCOMPARE(shownError(dialog, "email"),
                 "Bitte geben Sie eine gültige E-Mail-Adresse ein, z. B. name@beispiel.de.");
    }

    void textFieldsStopAtMaximumLength() {
        const Library library;
        const MemberDialog dialog(library.service);
        QCOMPARE(textField(dialog, "firstName").maxLength(), 100);
        QCOMPARE(textField(dialog, "lastName").maxLength(), 100);
        QCOMPARE(textField(dialog, "email").maxLength(), 254);
    }
};

int runMemberDialogTest(const QStringList& arguments) {
    MemberDialogTest test;
    return QTest::qExec(&test, arguments);
}

#include "MemberDialogTest.moc"
