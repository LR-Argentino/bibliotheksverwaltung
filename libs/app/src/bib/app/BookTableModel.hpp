#ifndef BIBLIOTHEKSVERWALTUNG_BOOKTABLEMODEL_HPP
#define BIBLIOTHEKSVERWALTUNG_BOOKTABLEMODEL_HPP

#include <vector>

#include <QAbstractTableModel>
#include <QVariant>

#include "bib/Book.hpp"

namespace bib::app {
    // Stellt eine Liste von Büchern als Tabelle bereit: eine Zeile je Buch.
    class BookTableModel : public QAbstractTableModel {
        Q_OBJECT

    public:
        // In der Reihenfolge der Spalten.
        enum class Column { Id, Title, Author, Isbn, Year, Status };

        using QAbstractTableModel::QAbstractTableModel;

        // Ersetzt alle Zeilen.
        void setItems(std::vector<Book> items);

        // row zählt im Modell, nicht in der sortierten Anzeige, und muss vorhanden sein.
        const Book& itemAt(int row) const;

        int rowCount(const QModelIndex& parent = {}) const override;
        int columnCount(const QModelIndex& parent = {}) const override;
        QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
        QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    private:
        std::vector<Book> items_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_BOOKTABLEMODEL_HPP
