#include "bib/app/LoanView.hpp"

#include <cstdint>
#include <optional>
#include <utility>

#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include "bib/Book.hpp"
#include "bib/LibraryService.hpp"
#include "bib/LocalTime.hpp"
#include "bib/Member.hpp"
#include "bib/app/Heading.hpp"
#include "bib/app/IdField.hpp"
#include "bib/app/MessageDialogs.hpp"
#include "bib/app/PreviewBox.hpp"
#include "bib/app/RecordText.hpp"
#include "bib/app/StringConversion.hpp"
#include "bib/app/Theme.hpp"
#include "bib/app/TransactionTable.hpp"

namespace bib::app {
    namespace {
        using Content = PreviewBox::Content;

        constexpr int formSpacing = 16;
        constexpr int formPadding = 16;
        constexpr int fieldSpacing = 10;

        std::optional<Content> memberPreview(const LibraryService& service, std::optional<std::uint32_t> id) {
            if (!id) {
                return std::nullopt;
            }
            const auto found = service.findMember(*id);
            if (!found.ok()) {
                return std::nullopt;
            }
            const Member& member = *found.value();
            return Content{.title = fullName(member), .text = toQString(member.email()), .status = std::nullopt};
        }

        // Bei einem ausgeliehenen Buch steht statt des Autors da, wer es hat.
        std::optional<Content> bookPreview(const LibraryService& service, std::optional<std::uint32_t> id) {
            if (!id) {
                return std::nullopt;
            }
            const auto found = service.findBook(*id);
            if (!found.ok()) {
                return std::nullopt;
            }
            const Book& book = *found.value();
            return Content{
                .title = toQString(book.title()),
                .text = book.isAvailable() ? toQString(book.author()) : borrowerText(service, book),
                .status = book.status(),
            };
        }

        PreviewBox* createPreview(const QString& name, QWidget* parent) {
            auto* preview = new PreviewBox(parent);
            preview->setObjectName(name);
            return preview;
        }
    }

    LoanView::LoanView(LibraryService& service, Clock clock, QWidget* parent)
        : QWidget(parent),
          service_(service),
          clock_(std::move(clock)),
          lendMember_(new IdField(IdField::Kind::Member, "lendMemberId", this)),
          lendBook_(new IdField(IdField::Kind::Book, "lendBookId", this)),
          returnBook_(new IdField(IdField::Kind::Book, "returnBookId", this)),
          lendMemberPreview_(createPreview("lendMemberIdPreview", this)),
          lendBookPreview_(createPreview("lendBookIdPreview", this)),
          returnBookPreview_(createPreview("returnBookIdPreview", this)),
          table_(new TransactionTable(this)) {
        auto* forms = new QHBoxLayout;
        forms->setSpacing(formSpacing);
        forms->addWidget(createLendBox(), 1);
        forms->addWidget(createReturnBox(), 1);

        auto* today = new QGroupBox("Heutige Vorgänge", this);
        auto* todayLayout = new QVBoxLayout(today);
        todayLayout->setContentsMargins(1, 0, 1, 1);
        todayLayout->addWidget(table_);

        auto* layout = createPageLayout(this);
        layout->addWidget(createHeading("Ausleihe & Rückgabe", this));
        layout->addLayout(forms);
        layout->addWidget(today, 1);

        for (const IdField* field : {lendMember_, lendBook_, returnBook_}) {
            connect(field, &IdField::changed, this, &LoanView::onInputChanged);
        }
    }

    void LoanView::onInputChanged() {
        // Ein falsches Präfix hat das Feld selbst schon gemeldet.
        showPreview();
    }

    void LoanView::showPreview() {
        lendMemberPreview_->showContent(memberPreview(service_, lendMember_->id()));
        lendBookPreview_->showContent(bookPreview(service_, lendBook_->id()));
        returnBookPreview_->showContent(bookPreview(service_, returnBook_->id()));
    }

    void LoanView::onLend() {
        // Beide Felder prüfen, damit auch beide ihre Meldung zeigen.
        const std::optional<std::uint32_t> memberId = lendMember_->requireId();
        const std::optional<std::uint32_t> bookId = lendBook_->requireId();
        if (!memberId || !bookId) {
            return;
        }
        const auto lent = service_.lendBook(*memberId, *bookId);
        if (!lent.ok()) {
            showFailure(this, "Ausleihe buchen", lent);
            return;
        }
        lendMember_->clear();
        lendBook_->clear();
        lendMember_->setFocus();
        showPreview();
        showTodaysTransactions();
        emit dataChanged();
    }

    void LoanView::onReturn() {
        const std::optional<std::uint32_t> bookId = returnBook_->requireId();
        if (!bookId) {
            return;
        }
        const auto returned = service_.returnBook(*bookId);
        if (!returned.ok()) {
            showFailure(this, "Rückgabe buchen", returned);
            return;
        }
        returnBook_->clear();
        returnBook_->setFocus();
        // Dasselbe Buch kann auch im Feld für die Ausleihe stehen.
        showPreview();
        showTodaysTransactions();
        emit dataChanged();
    }

    void LoanView::showEvent(QShowEvent* event) {
        QWidget::showEvent(event);
        showPreview();
        showTodaysTransactions();
    }

    QGroupBox* LoanView::createLendBox() {
        auto* button = new QPushButton("Ausleihe buchen", this);
        button->setObjectName("lend");
        setButtonStyle(*button, ButtonStyle::Primary);
        connect(button, &QPushButton::clicked, this, &LoanView::onLend);

        auto* box = new QGroupBox("Ausleihen", this);
        auto* layout = new QVBoxLayout(box);
        layout->setContentsMargins(formPadding, 0, formPadding, formPadding);
        layout->setSpacing(fieldSpacing);
        layout->addWidget(lendMember_);
        layout->addWidget(lendMemberPreview_);
        layout->addWidget(lendBook_);
        layout->addWidget(lendBookPreview_);
        layout->addStretch();
        layout->addWidget(button);
        return box;
    }

    QGroupBox* LoanView::createReturnBox() {
        auto* button = new QPushButton("Rückgabe buchen", this);
        button->setObjectName("return");
        setButtonStyle(*button, ButtonStyle::Primary);
        connect(button, &QPushButton::clicked, this, &LoanView::onReturn);

        auto* box = new QGroupBox("Rückgabe", this);
        auto* layout = new QVBoxLayout(box);
        layout->setContentsMargins(formPadding, 0, formPadding, formPadding);
        layout->setSpacing(fieldSpacing);
        layout->addWidget(returnBook_);
        layout->addWidget(returnBookPreview_);
        layout->addStretch();
        layout->addWidget(button);
        return box;
    }

    void LoanView::showTodaysTransactions() {
        const auto report = service_.dailyReport(localDate(clock_()));
        if (!report.ok()) {
            showFailure(this, "Heutige Vorgänge", report);
            return;
        }
        table_->showTransactions(report.value()->transactions());
    }
}
