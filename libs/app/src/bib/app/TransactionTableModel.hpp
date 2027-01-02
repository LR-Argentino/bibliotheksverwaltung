#ifndef BIBLIOTHEKSVERWALTUNG_TRANSACTIONTABLEMODEL_HPP
#define BIBLIOTHEKSVERWALTUNG_TRANSACTIONTABLEMODEL_HPP

#include <vector>

#include <QAbstractTableModel>
#include <QVariant>

#include "bib/Transaction.hpp"

namespace bib::app {
    // Stellt eine Liste von Ausleihen und Rückgaben als Tabelle bereit: eine Zeile je Vorgang.
    class TransactionTableModel : public QAbstractTableModel {
        Q_OBJECT

    public:
        // In der Reihenfolge der Spalten.
        enum class Column { Time, Type, Book, Member };

        using QAbstractTableModel::QAbstractTableModel;

        // Ersetzt alle Zeilen.
        void setItems(std::vector<Transaction> items);

        // row zählt im Modell, nicht in der sortierten Anzeige, und muss vorhanden sein.
        const Transaction& itemAt(int row) const;

        int rowCount(const QModelIndex& parent = {}) const override;
        int columnCount(const QModelIndex& parent = {}) const override;
        QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
        QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    private:
        std::vector<Transaction> items_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_TRANSACTIONTABLEMODEL_HPP
