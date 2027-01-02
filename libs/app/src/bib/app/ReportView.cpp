#include "bib/app/ReportView.hpp"

#include <utility>

#include <QDate>
#include <QDateEdit>
#include <QFrame>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

#include "bib/DailyReport.hpp"
#include "bib/LibraryService.hpp"
#include "bib/LocalTime.hpp"
#include "bib/app/Colors.hpp"
#include "bib/app/DateText.hpp"
#include "bib/app/Heading.hpp"
#include "bib/app/MessageDialogs.hpp"
#include "bib/app/Theme.hpp"
#include "bib/app/TransactionTable.hpp"

namespace bib::app {
    namespace {
        constexpr int countPixelSize = 28;
        constexpr int countSpacing = 12;
        constexpr int dateFieldWidth = 150;

        QLabel* createCount(const QString& name, const char* color, QWidget* parent) {
            auto* count = new QLabel(parent);
            count->setObjectName(name);
            count->setStyleSheet(
                QString("color: %1; font-size: %2px; font-weight: 700;").arg(color).arg(countPixelSize));
            return count;
        }

        QFrame* createCountCard(const QString& title, QLabel* count, QWidget* parent) {
            auto* card = new QFrame(parent);
            card->setProperty("card", true);
            auto* caption = new QLabel(title, card);
            caption->setProperty("textStyle", "secondary");
            auto* layout = new QVBoxLayout(card);
            layout->setContentsMargins(16, 14, 16, 14);
            layout->setSpacing(4);
            layout->addWidget(caption);
            layout->addWidget(count);
            return card;
        }
    }

    ReportView::ReportView(const LibraryService& service, Clock clock, QWidget* parent)
        : QWidget(parent),
          service_(service),
          clock_(std::move(clock)),
          date_(new QDateEdit(this)),
          lendCount_(createCount("lendCount", colors::lentText, this)),
          returnCount_(createCount("returnCount", colors::returnedText, this)),
          transactions_(new QGroupBox(this)),
          table_(new TransactionTable(this)) {
        date_->setObjectName("date");
        date_->setCalendarPopup(true);
        date_->setFixedWidth(dateFieldWidth);
        date_->setDisplayFormat(dateFormat);
        date_->setMaximumDate(today());
        date_->setDate(today());

        auto* caption = new QLabel("Datum", this);
        caption->setBuddy(date_);
        auto* header = new QHBoxLayout;
        header->addWidget(createHeading("Tagesbericht", this));
        header->addStretch();
        header->addWidget(caption);
        header->addWidget(date_);

        auto* counts = new QHBoxLayout;
        counts->setSpacing(countSpacing);
        counts->addWidget(createCountCard("Ausleihen", lendCount_, this));
        counts->addWidget(createCountCard("Rückgaben", returnCount_, this));

        transactions_->setObjectName("transactions");
        auto* transactionsLayout = new QVBoxLayout(transactions_);
        transactionsLayout->setContentsMargins(1, 0, 1, 1);
        transactionsLayout->addWidget(table_);

        auto* layout = createPageLayout(this);
        layout->addLayout(header);
        layout->addLayout(counts);
        layout->addWidget(transactions_, 1);

        connect(date_, &QDateEdit::dateChanged, this, &ReportView::onDateChanged);
    }

    void ReportView::onDateChanged(QDate date) {
        const auto report = service_.dailyReport(toYearMonthDay(date));
        if (!report.ok()) {
            showFailure(this, "Tagesbericht", report);
            return;
        }
        showReport(*report.value());
    }

    void ReportView::showReport(const DailyReport& report) {
        lendCount_->setText(QString::number(report.lendCount()));
        returnCount_->setText(QString::number(report.returnCount()));
        transactions_->setTitle("Vorgänge am " + toQDate(report.date()).toString(dateFormat));
        table_->showTransactions(report.transactions());
    }

    void ReportView::showEvent(QShowEvent* event) {
        QWidget::showEvent(event);
        date_->setMaximumDate(today());
        onDateChanged(date_->date());
    }

    QDate ReportView::today() const {
        return toQDate(localDate(clock_()));
    }
}
