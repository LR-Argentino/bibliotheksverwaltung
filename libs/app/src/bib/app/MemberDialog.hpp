#ifndef BIBLIOTHEKSVERWALTUNG_MEMBERDIALOG_HPP
#define BIBLIOTHEKSVERWALTUNG_MEMBERDIALOG_HPP

#include "bib/MemberInput.hpp"
#include "bib/app/FormDialog.hpp"

class QLineEdit;

namespace bib {
    class LibraryService;
    class Member;
}

namespace bib::app {
    // Legt eine Person an oder bearbeitet sie. Der Dialog speichert nicht selbst:
    // Nach "Speichern" liefert exec() Accepted und input() die Eingabe.
    class MemberDialog final : public FormDialog {
        Q_OBJECT

    public:
        // Neue Person. service muss länger leben als der Dialog.
        explicit MemberDialog(const LibraryService& service, QWidget* parent = nullptr);

        // Vorhandene Person bearbeiten.
        MemberDialog(const LibraryService& service, const Member& member, QWidget* parent = nullptr);

        void validateFields() override;

        // Die Eingabe, wie sie in den Feldern steht, auch wenn sie ungültig ist.
        MemberInput input() const;

    private:
        const LibraryService& service_;
        QLineEdit* firstName_;
        QLineEdit* lastName_;
        QLineEdit* email_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_MEMBERDIALOG_HPP
