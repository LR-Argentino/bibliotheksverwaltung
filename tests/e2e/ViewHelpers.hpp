#ifndef BIBLIOTHEKSVERWALTUNG_VIEWHELPERS_HPP
#define BIBLIOTHEKSVERWALTUNG_VIEWHELPERS_HPP

#include <QCoreApplication>
#include <QInputMethodEvent>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QStringList>
#include <QtTest>

#include "bib/app/SortableTable.hpp"

// Gemeinsame Helfer für die Tests der Ansichten und Dialoge. view ist jeweils die Ansicht oder der Dialog.

inline bib::app::SortableTable& tableOf(const QWidget& view) {
    return *view.findChild<bib::app::SortableTable*>("table");
}

inline QStringList shownColumn(const QWidget& view, int column) {
    QStringList texts;
    const QAbstractItemModel& model = *tableOf(view).model();
    for (int row = 0; row < model.rowCount(); ++row) {
        texts << model.index(row, column).data().toString();
    }
    return texts;
}

inline QStringList shownRow(const QWidget& view, int row) {
    QStringList texts;
    const QAbstractItemModel& model = *tableOf(view).model();
    for (int column = 0; column < model.columnCount(); ++column) {
        texts << model.index(row, column).data().toString();
    }
    return texts;
}

inline void clickRow(const QWidget& view, int shownRow) {
    bib::app::SortableTable& table = tableOf(view);
    QTest::mouseClick(table.viewport(), Qt::LeftButton, Qt::NoModifier,
                      table.visualRect(table.model()->index(shownRow, 0)).center());
}

inline QPushButton& buttonOf(const QWidget& view, const QString& name) {
    return *view.findChild<QPushButton*>(name);
}

inline void clickButtonOf(const QWidget& view, const QString& name) {
    QTest::mouseClick(&buttonOf(view, name), Qt::LeftButton);
}

inline QLineEdit& searchFieldOf(const QWidget& view) {
    return *view.findChild<QLineEdit*>("search");
}

// Alle Texte der Detailspalte in der Reihenfolge ihrer Anzeige.
inline QStringList detailTexts(const QWidget& view) {
    QStringList texts;
    for (const QLabel* label : view.findChild<QWidget*>("details")->findChildren<QLabel*>()) {
        texts << label->text();
    }
    return texts;
}

// keyClicks kennt keine Umlaute. So kommt Text an, den eine Eingabemethode liefert.
inline void enterText(QLineEdit& field, const QString& text) {
    QInputMethodEvent event;
    event.setCommitString(text);
    QCoreApplication::sendEvent(&field, &event);
}

// Ersetzt den Inhalt eines Textfelds über die Tastatur.
inline void fill(const QWidget& view, const QString& name, const QString& text) {
    auto* field = view.findChild<QLineEdit*>(name);
    field->selectAll();
    QTest::keyClicks(field, text);
}

inline bool isMarked(const QWidget& view, const QString& name) {
    return view.findChild<QWidget*>(name)->property("invalid").toBool();
}

// Meldung unter einem Feld. Leer, solange keine zu sehen ist.
inline QString shownError(const QWidget& view, const QString& name) {
    const auto* label = view.findChild<QLabel*>(name + "Error");
    return label->isHidden() ? QString() : label->text();
}

// Alle Texte der Kontrollanzeige unter einem ID-Feld. Leer, solange sie nicht zu sehen ist.
inline QStringList previewTexts(const QWidget& view, const QString& name) {
    const auto* preview = view.findChild<QWidget*>(name + "Preview");
    QStringList texts;
    if (!preview->isHidden()) {
        for (const QLabel* label : preview->findChildren<QLabel*>()) {
            texts << label->text();
        }
    }
    return texts;
}

#endif //BIBLIOTHEKSVERWALTUNG_VIEWHELPERS_HPP
