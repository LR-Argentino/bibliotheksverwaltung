#ifndef BIBLIOTHEKSVERWALTUNG_REPORTVIEW_HPP
#define BIBLIOTHEKSVERWALTUNG_REPORTVIEW_HPP

#include <QWidget>

#include "bib/Clock.hpp"

class QDate;
class QDateEdit;
class QGroupBox;
class QLabel;

namespace bib {
    class DailyReport;
    class LibraryService;
}

namespace bib::app {
    class TransactionTable;

    // Ansicht "Tagesbericht".
    class ReportView final : public QWidget {
        Q_OBJECT

    public:
        // service muss länger leben als die Ansicht.
        ReportView(const LibraryService& service, Clock clock, QWidget* parent = nullptr);

        void onDateChanged(QDate date);
        void showReport(const DailyReport& report);

    protected:
        // Inzwischen kann gebucht worden sein oder ein neuer Tag begonnen haben.
        void showEvent(QShowEvent* event) override;

    private:
        QDate today() const;

        const LibraryService& service_;
        Clock clock_;
        QDateEdit* date_;
        QLabel* lendCount_;
        QLabel* returnCount_;
        QGroupBox* transactions_;
        TransactionTable* table_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_REPORTVIEW_HPP
