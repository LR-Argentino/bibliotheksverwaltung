#ifndef BIBLIOTHEKSVERWALTUNG_MEMBERTABLEMODEL_HPP
#define BIBLIOTHEKSVERWALTUNG_MEMBERTABLEMODEL_HPP

#include <vector>

#include <QAbstractTableModel>
#include <QVariant>

#include "bib/Member.hpp"

namespace bib::app {
    // Stellt eine Liste von Ausleihenden als Tabelle bereit: eine Zeile je Person.
    class MemberTableModel : public QAbstractTableModel {
        Q_OBJECT

    public:
        // In der Reihenfolge der Spalten.
        enum class Column { Id, Name, Email };

        using QAbstractTableModel::QAbstractTableModel;

        // Ersetzt alle Zeilen.
        void setItems(std::vector<Member> items);

        // row zählt im Modell, nicht in der sortierten Anzeige, und muss vorhanden sein.
        const Member& itemAt(int row) const;

        int rowCount(const QModelIndex& parent = {}) const override;
        int columnCount(const QModelIndex& parent = {}) const override;
        QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
        QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    private:
        std::vector<Member> items_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_MEMBERTABLEMODEL_HPP
