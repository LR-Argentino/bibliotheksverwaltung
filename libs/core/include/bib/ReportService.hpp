#ifndef BIBLIOTHEKSVERWALTUNG_REPORTSERVICE_HPP
#define BIBLIOTHEKSVERWALTUNG_REPORTSERVICE_HPP

#include <chrono>

#include "bib/DailyReport.hpp"
#include "bib/TransactionRepository.hpp"

namespace bib {
    // Erstellt Berichte aus den Vorgängen des übergebenen Repositorys.
    class ReportService {
    public:
        // Das Repository gehört dem Aufrufer und muss länger leben als der ReportService.
        explicit ReportService(const TransactionRepository& transactions);

        // Ausleihen und Rückgaben dieses Tages in Ortszeit.
        DailyReport createDailyReport(std::chrono::year_month_day date) const;

    private:
        // Nie nullptr. Ein Zeiger statt einer Referenz, damit die Klasse zuweisbar bleibt (C.12).
        const TransactionRepository* transactions_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_REPORTSERVICE_HPP
