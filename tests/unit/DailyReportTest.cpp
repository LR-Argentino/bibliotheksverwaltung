#include <chrono>
#include <vector>

#include <gtest/gtest.h>

#include "bib/DailyReport.hpp"
#include "bib/Transaction.hpp"

TEST(DailyReportTest, CountsLoansAndReturns) {
    const std::chrono::year_month_day date{std::chrono::year{2026}, std::chrono::December, std::chrono::day{29}};
    const std::vector<bib::Transaction> transactions{
        {.id = 1, .type = bib::TransactionType::Lend},
        {.id = 2, .type = bib::TransactionType::Return},
        {.id = 3, .type = bib::TransactionType::Lend},
    };

    const bib::DailyReport report(date, transactions);

    EXPECT_TRUE(report.date() == date);
    EXPECT_EQ(report.lendCount(), 2);
    EXPECT_EQ(report.returnCount(), 1);
    ASSERT_EQ(report.transactions().size(), 3);
    EXPECT_EQ(report.transactions()[0].id, 1);
    EXPECT_EQ(report.transactions()[1].id, 2);
    EXPECT_EQ(report.transactions()[2].id, 3);
}

TEST(DailyReportTest, IsEmptyWithoutTransactions) {
    const std::chrono::year_month_day date{std::chrono::year{2026}, std::chrono::December, std::chrono::day{29}};

    const bib::DailyReport report(date, {});

    EXPECT_EQ(report.lendCount(), 0);
    EXPECT_EQ(report.returnCount(), 0);
    EXPECT_TRUE(report.transactions().empty());
}
