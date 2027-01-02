#ifndef BIBLIOTHEKSVERWALTUNG_RECORDVIEW_HPP
#define BIBLIOTHEKSVERWALTUNG_RECORDVIEW_HPP

#include <cstdint>
#include <optional>
#include <string>

#include <QWidget>

#include "bib/app/DetailsPanel.hpp"

class QAbstractItemModel;
class QHBoxLayout;
class QPushButton;

namespace bib::app {
    class SortableTable;

    // Gemeinsamer Teil von BookView und MemberView: Überschrift, Knöpfe, Suchfeld, Tabelle und Detailspalte.
    class RecordView : public QWidget {
        Q_OBJECT

    public:
        void onSearchChanged(const QString& text);
        virtual void onAdd() = 0;
        virtual void onEdit() = 0;
        virtual void onDelete() = 0;

        // Liest den Bestand neu. Die Auswahl bleibt, solange der Datensatz noch angezeigt wird.
        void refresh();

    signals:
        // Ein Datensatz wurde angelegt, geändert oder gelöscht und gespeichert.
        void dataChanged();

    protected:
        struct Texts {
            QString title;
            QString addButton;
            QString searchHint;
        };

        RecordView(const Texts& texts, QWidget* parent);

        // Muss im Konstruktor der Unterklasse genau einmal aufgerufen werden. Die Tabelle übernimmt model.
        SortableTable& createTable(QAbstractItemModel* model);

        // Setzt ein Bedienelement rechts neben das Suchfeld.
        void addFilter(const QString& label, QWidget* filter);

        // Zeile des ausgewählten Datensatzes im Modell.
        std::optional<int> selectedRow() const;

        // Nach einer gespeicherten Änderung: neu lesen, diesen Datensatz auswählen und dataChanged() melden.
        void finishChange(std::optional<std::uint32_t> selectedId);

    private:
        // Füllt das Modell mit den Treffern. Ein Filter der Unterklasse gilt zusätzlich.
        virtual void loadItems(const std::string& query) = 0;
        virtual std::uint32_t idAt(int row) const = 0;
        virtual Details detailsAt(int row) const = 0;

        void reload(std::optional<std::uint32_t> selectedId);

        // Passt Detailspalte und Knöpfe an die Auswahl an.
        void showSelection();

        QString query_;
        QHBoxLayout* filterRow_;
        QHBoxLayout* contentRow_;
        QPushButton* editButton_;
        QPushButton* deleteButton_;
        DetailsPanel* details_;
        SortableTable* table_ = nullptr;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_RECORDVIEW_HPP
