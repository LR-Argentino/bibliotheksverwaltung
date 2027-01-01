#include "bib/ReportService.hpp"

namespace bib {
    ReportService::ReportService(const TransactionRepository& transactions)
        : transactions_(&transactions) {}

    DailyReport ReportService::createDailyReport(std::chrono::year_month_day date) const {
        return DailyReport(date, transactions_->findByDate(date));
    }
}
