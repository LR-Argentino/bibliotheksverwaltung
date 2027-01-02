#ifndef BIBLIOTHEKSVERWALTUNG_SORTABLETABLE_HPP
#define BIBLIOTHEKSVERWALTUNG_SORTABLETABLE_HPP

#include <optional>

#include <QTableView>

class QAbstractItemModel;
class QSortFilterProxyModel;

namespace bib::app {
    // Gemeinsame Tabelle aller Ansichten: Ein Klick auf einen Spaltenkopf sortiert, ausgewählt wird eine ganze Zeile.
    // Bis zum ersten Klick gilt die Reihenfolge des Modells.
    class SortableTable : public QTableView {
        Q_OBJECT

    public:
        // Das Modell gehört dem Aufrufer und muss länger leben als die Tabelle.
        explicit SortableTable(QAbstractItemModel& model, QWidget* parent = nullptr);

        // Zeile des ausgewählten Datensatzes im Modell, passend zu itemAt(row). Leer ohne Auswahl.
        std::optional<int> selectedRow() const;

        // Wählt den Datensatz aus und scrollt zu ihm. row zählt wie bei selectedRow() im Modell.
        void selectModelRow(int row);

    private:
        QSortFilterProxyModel* proxy_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_SORTABLETABLE_HPP
