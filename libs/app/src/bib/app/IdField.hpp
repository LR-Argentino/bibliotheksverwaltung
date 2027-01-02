#ifndef BIBLIOTHEKSVERWALTUNG_IDFIELD_HPP
#define BIBLIOTHEKSVERWALTUNG_IDFIELD_HPP

#include <cstdint>
#include <optional>

#include <QWidget>

class QLabel;
class QLineEdit;

namespace bib::app {
    // Eingabefeld für eine Buch-ID oder Ausweis-Nr. mit Beschriftung und Meldung.
    // Ein falsches Präfix meldet es sofort, eine noch unvollständige ID erst beim Buchen.
    class IdField : public QWidget {
        Q_OBJECT

    public:
        enum class Kind { Book, Member };

        // name ist der Objektname des Textfelds.
        IdField(Kind kind, const QString& name, QWidget* parent = nullptr);

        // Leer, solange keine gültige ID im Feld steht. Ob der Datensatz existiert, prüft LibraryService.
        std::optional<std::uint32_t> id() const;

        // Wie id(), zeigt aber auch die Meldung zu einer fehlenden oder unvollständigen ID.
        std::optional<std::uint32_t> requireId();

        void clear();

    signals:
        // Der Text hat sich geändert, durch Tippen oder durch das Programm.
        void changed();

    private:
        void onTextChanged();

        // Ein leerer Text entfernt die Markierung.
        void showError(const QString& message);

        Kind kind_;
        QLineEdit* editor_;
        QLabel* error_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_IDFIELD_HPP
