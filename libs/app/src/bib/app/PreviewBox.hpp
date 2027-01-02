#ifndef BIBLIOTHEKSVERWALTUNG_PREVIEWBOX_HPP
#define BIBLIOTHEKSVERWALTUNG_PREVIEWBOX_HPP

#include <optional>

#include <QFrame>
#include <QString>

#include "bib/BookStatus.hpp"

class QLabel;

namespace bib::app {
    // Kontrollanzeige unter einem ID-Feld: Name oder Titel, weitere Angaben und bei Büchern der Status.
    class PreviewBox : public QFrame {
        Q_OBJECT

    public:
        struct Content {
            QString title;
            QString text;
            // Leer bei Personen.
            std::optional<BookStatus> status;
        };

        explicit PreviewBox(QWidget* parent = nullptr);

        // Ohne Inhalt ist die Anzeige unsichtbar.
        void showContent(const std::optional<Content>& content);

    private:
        QLabel* title_;
        QLabel* text_;
        QLabel* status_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_PREVIEWBOX_HPP
