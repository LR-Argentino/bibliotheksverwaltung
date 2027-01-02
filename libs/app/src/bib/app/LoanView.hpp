#ifndef BIBLIOTHEKSVERWALTUNG_LOANVIEW_HPP
#define BIBLIOTHEKSVERWALTUNG_LOANVIEW_HPP

#include <QWidget>

#include "bib/Clock.hpp"

class QGroupBox;

namespace bib {
    class LibraryService;
}

namespace bib::app {
    class IdField;
    class PreviewBox;
    class TransactionTable;

    // Ansicht "Ausleihe & Rückgabe".
    class LoanView final : public QWidget {
        Q_OBJECT

    public:
        // service muss länger leben als die Ansicht.
        LoanView(LibraryService& service, Clock clock, QWidget* parent = nullptr);

        void onInputChanged();

        // Zeigt Name, Titel und Status zu den eingegebenen IDs. Ohne passenden Datensatz bleibt die Anzeige leer.
        void showPreview();

        void onLend();
        void onReturn();

    signals:
        // Eine Ausleihe oder Rückgabe wurde gebucht und gespeichert.
        void dataChanged();

    protected:
        // Bestand und Datum können sich geändert haben, während eine andere Ansicht offen war.
        void showEvent(QShowEvent* event) override;

    private:
        QGroupBox* createLendBox();
        QGroupBox* createReturnBox();
        void showTodaysTransactions();

        LibraryService& service_;
        Clock clock_;
        IdField* lendMember_;
        IdField* lendBook_;
        IdField* returnBook_;
        PreviewBox* lendMemberPreview_;
        PreviewBox* lendBookPreview_;
        PreviewBox* returnBookPreview_;
        TransactionTable* table_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_LOANVIEW_HPP
