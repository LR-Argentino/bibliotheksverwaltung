#ifndef BIBLIOTHEKSVERWALTUNG_FORMDIALOG_HPP
#define BIBLIOTHEKSVERWALTUNG_FORMDIALOG_HPP

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

#include <QDialog>

#include "bib/FieldError.hpp"

class QFormLayout;
class QLabel;
class QLineEdit;
class QPushButton;

namespace bib::app {
    // Gemeinsamer Teil von BookDialog und MemberDialog: ID, Eingabefelder mit Meldung, "Abbrechen" und "Speichern".
    // Die Feldnamen sind dieselben wie in FieldError.
    class FormDialog : public QDialog {
        Q_OBJECT

    public:
        // Prüft alle Felder und sperrt "Speichern", bis alle gültig sind.
        // Markiert nur Felder, die schon bearbeitet oder verlassen wurden. Ein neuer Dialog zeigt also keine Fehler.
        virtual void validateFields() = 0;

        // Markiert das Feld, zeigt die Meldung darunter und sperrt "Speichern".
        void markInvalid(std::string_view field, std::string_view message);

    protected:
        FormDialog(const QString& title, const QString& idLabel, QWidget* parent);

        // Ersetzt den Hinweis "Wird automatisch vergeben.".
        void setId(const QString& id);

        // Das Textfeld gehört dem Dialog und wird bei jeder Änderung geprüft.
        QLineEdit* addTextField(const std::string& name, const QString& label, std::size_t maxLength);

        // Der Dialog übernimmt editor. Der Aufrufer meldet Änderungen mit fieldEdited(name).
        void addField(const std::string& name, const QString& label, QWidget* editor);
        void fieldEdited(std::string_view name);

        // Füllt ein Feld mit einem gespeicherten Text, ohne ihn zu kürzen.
        static void setStoredText(QLineEdit& field, std::string_view text);

        // Zeigt das Ergebnis einer Prüfung an.
        void showValidation(bool valid, const std::vector<FieldError>& errors);

        // Bemerkt, dass ein Feld verlassen wurde.
        bool eventFilter(QObject* watched, QEvent* event) override;

    private:
        struct Field {
            std::string name;
            QWidget* editor;
            QLabel* error;
            bool visited = false;
        };

        // nullptr, wenn es kein Feld mit diesem Namen gibt.
        Field* findField(std::string_view name);

        // Ein offener Dialog wird für eine mehrzeilige Meldung nicht von selbst höher.
        void growToFit();

        QLineEdit* id_;
        QFormLayout* form_;
        QPushButton* saveButton_;
        std::vector<Field> fields_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_FORMDIALOG_HPP
