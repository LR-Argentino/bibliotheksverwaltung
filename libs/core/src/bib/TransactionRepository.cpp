#include "bib/TransactionRepository.hpp"

#include <algorithm>
#include <utility>

#include "bib/LocalTime.hpp"
#include "bib/TransactionType.hpp"

namespace bib {
    TransactionRepository::TransactionRepository(StoredList<Transaction> stored)
        : transactions_(std::move(stored.items)),
          nextId_(stored.nextId) {}

    const std::vector<Transaction>& TransactionRepository::transactions() const {
        return transactions_;
    }

    std::uint32_t TransactionRepository::nextId() const {
        return nextId_;
    }

    void TransactionRepository::add(Transaction transaction) {
        if (!transactions_.empty()) {
            transaction.timestamp = std::max(transaction.timestamp, transactions_.back().timestamp);
        }

        const std::uint32_t id = transaction.id;
        transactions_.push_back(std::move(transaction));
        nextId_ = id + 1;
    }

    void TransactionRepository::undoAdd() {
        nextId_ = transactions_.back().id;
        transactions_.pop_back();
    }

    std::vector<Transaction> TransactionRepository::findByDate(std::chrono::year_month_day date) const {
        const auto first = std::lower_bound(
            transactions_.begin(), transactions_.end(), date,
            [](const Transaction& transaction, std::chrono::year_month_day searchedDate) {
                return localDate(transaction.timestamp) < searchedDate;
            });
        const auto last = std::upper_bound(
            first, transactions_.end(), date,
            [](std::chrono::year_month_day searchedDate, const Transaction& transaction) {
                return searchedDate < localDate(transaction.timestamp);
            });
        return {first, last};
    }

    std::optional<std::chrono::sys_seconds> TransactionRepository::lastLendOf(std::uint32_t bookId) const {
        const auto lastLend = std::find_if(
            transactions_.rbegin(), transactions_.rend(),
            [bookId](const Transaction& transaction) {
                return transaction.type == TransactionType::Lend && transaction.bookId == bookId;
            });
        if (lastLend == transactions_.rend()) {
            return std::nullopt;
        }
        return lastLend->timestamp;
    }
}
