#include "bib/DailyReport.hpp"

#include <algorithm>
#include <utility>

namespace bib {
    DailyReport::DailyReport(std::chrono::year_month_day date, std::vector<Transaction> transactions)
        : date_(date),
          transactions_(std::move(transactions)) {}

    std::chrono::year_month_day DailyReport::date() const { return date_; }
    std::size_t DailyReport::lendCount() const { return countOf(TransactionType::Lend); }
    std::size_t DailyReport::returnCount() const { return countOf(TransactionType::Return); }
    const std::vector<Transaction>& DailyReport::transactions() const { return transactions_; }

    std::size_t DailyReport::countOf(TransactionType type) const {
        const auto count = std::count_if(
            transactions_.begin(), transactions_.end(),
            [type](const Transaction& transaction) { return transaction.type == type; });
        return static_cast<std::size_t>(count);
    }
}
