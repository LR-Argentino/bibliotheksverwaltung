#ifndef BIBLIOTHEKSVERWALTUNG_BOOKDIALOG_HPP
#define BIBLIOTHEKSVERWALTUNG_BOOKDIALOG_HPP

#include "bib/BookInput.hpp"
#include "bib/app/FormDialog.hpp"

class QLineEdit;
class QSpinBox;

namespace bib {
    class Book;
    class LibraryService;
}

namespace bib::app {
    // Legt ein Buch an oder bearbeitet es. Der Dialog speichert nicht selbst:
    // Nach "Speichern" liefert exec() Accepted und input() die Eingabe.
    class BookDialog final : public FormDialog {
        Q_OBJECT

    public:
        // Neues Buch. service muss länger leben als der Dialog.
        BookDialog(const LibraryService& service, int currentYear, QWidget* parent = nullptr);

        // Vorhandenes Buch bearbeiten.
        BookDialog(const LibraryService& service, int currentYear, const Book& book, QWidget* parent = nullptr);

        void validateFields() override;

        // Die Eingabe, wie sie in den Feldern steht, auch wenn sie ungültig ist.
        BookInput input() const;

    private:
        const LibraryService& service_;
        QLineEdit* title_;
        QLineEdit* author_;
        QLineEdit* isbn_;
        QSpinBox* year_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_BOOKDIALOG_HPP
