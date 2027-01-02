#ifndef BIBLIOTHEKSVERWALTUNG_DETAILSPANEL_HPP
#define BIBLIOTHEKSVERWALTUNG_DETAILSPANEL_HPP

#include <optional>
#include <vector>

#include <QScrollArea>
#include <QString>

#include "bib/app/Badge.hpp"

namespace bib::app {
    // Inhalt der Detailspalte. Leere Teile werden nicht angezeigt.
    struct Details {
        struct Row {
            QString label;
            QString value;
            // Schild statt einfachem Text.
            std::optional<Badge> badge = std::nullopt;
            // Lange Werte erhalten eine ganze Zeile, sonst stehen zwei Angaben nebeneinander.
            bool wide = false;
        };

        // Ein ausgeliehenes Buch.
        struct Loan {
            QString title;
            QString id;
            QString since;
        };

        QString title;
        QString subtitle;
        std::vector<Row> rows;
        // Farbig hervorgehobener Hinweis.
        QString notice;
        QString listTitle;
        std::vector<Loan> list;
    };

    // Detailspalte neben der Tabelle. Passt der Inhalt nicht ins Fenster, lässt er sich scrollen.
    class DetailsPanel : public QScrollArea {
        Q_OBJECT

    public:
        explicit DetailsPanel(QWidget* parent = nullptr);

        // Ersetzt den bisherigen Inhalt.
        void showDetails(const Details& details);
        void clear();
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_DETAILSPANEL_HPP
