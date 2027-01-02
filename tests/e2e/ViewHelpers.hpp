#ifndef BIBLIOTHEKSVERWALTUNG_VIEWHELPERS_HPP
#define BIBLIOTHEKSVERWALTUNG_VIEWHELPERS_HPP

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QStringList>
#include <QtTest>

#include "bib/app/SortableTable.hpp"

// Gemeinsame Helfer für die Tests der Ansichten "Bücher" und "Ausleihende".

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

#endif //BIBLIOTHEKSVERWALTUNG_VIEWHELPERS_HPP
