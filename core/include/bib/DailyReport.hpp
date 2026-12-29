#ifndef BIBLIOTHEKSVERWALTUNG_DAILYREPORT_HPP
#define BIBLIOTHEKSVERWALTUNG_DAILYREPORT_HPP

#include <chrono>
#include <cstddef>
#include <vector>

#include "bib/Transaction.hpp"

namespace bib {
    class DailyReport {
    public:
        DailyReport(std::chrono::year_month_day date, std::vector<Transaction> transactions);

        std::chrono::year_month_day date() const;
        std::size_t lendCount() const;
        std::size_t returnCount() const;
        const std::vector<Transaction>& transactions() const;

    private:
        std::size_t countOf(TransactionType type) const;

        std::chrono::year_month_day date_;
        std::vector<Transaction> transactions_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_DAILYREPORT_HPP
