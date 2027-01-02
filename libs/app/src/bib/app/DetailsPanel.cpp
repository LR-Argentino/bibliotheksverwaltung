#include "bib/app/DetailsPanel.hpp"

#include <QFont>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

namespace bib::app {
    namespace {
        constexpr int panelWidth = 300;
        constexpr int titlePixelSize = 18;
        constexpr int captionPixelSize = 11;
        constexpr int cardPadding = 18;
        constexpr int cardSpacing = 14;
        constexpr int columnCount = 2;

        QLabel* createLabel(const QString& text, QWidget* parent) {
            auto* label = new QLabel(text, parent);
            // Sonst würde Qt einen Buchtitel wie "<b>Momo</b>" als HTML deuten.
            label->setTextFormat(Qt::PlainText);
            label->setWordWrap(true);
            label->setTextInteractionFlags(Qt::TextSelectableByMouse);
            return label;
        }

        // style ist ein Wert von "textStyle" aus Theme.cpp.
        QLabel* createStyledLabel(const QString& text, const char* style, QWidget* parent) {
            QLabel* const label = createLabel(text, parent);
            label->setProperty("textStyle", style);
            return label;
        }

        QLabel* createBoldLabel(const QString& text, QWidget* parent) {
            QLabel* const label = createLabel(text, parent);
            QFont font = label->font();
            font.setWeight(QFont::DemiBold);
            label->setFont(font);
            return label;
        }

        // "DETAILS", klein und gesperrt.
        QLabel* createCaption(QWidget* parent) {
            auto* caption = createStyledLabel("Details", "caption", parent);
            QFont font = caption->font();
            font.setPixelSize(captionPixelSize);
            font.setWeight(QFont::DemiBold);
            font.setCapitalization(QFont::AllUppercase);
            font.setLetterSpacing(QFont::PercentageSpacing, 106);
            caption->setFont(font);
            return caption;
        }

        QLayout* createField(const Details::Row& row, QWidget* parent) {
            auto* field = new QVBoxLayout;
            field->setSpacing(2);
            field->addWidget(createStyledLabel(row.label, "caption", parent));
            if (row.badge) {
                QLabel* const badge = createBadge(parent);
                showBadge(*badge, *row.badge, row.value);
                field->addWidget(badge);
            } else {
                field->addWidget(createLabel(row.value, parent));
            }
            return field;
        }

        QLayout* createFields(const std::vector<Details::Row>& rows, QWidget* parent) {
            auto* grid = new QGridLayout;
            grid->setHorizontalSpacing(12);
            grid->setVerticalSpacing(10);
            grid->setColumnStretch(0, 1);
            grid->setColumnStretch(1, 1);
            int line = 0;
            int column = 0;
            for (const Details::Row& row : rows) {
                if (row.wide && column > 0) {
                    ++line;
                    column = 0;
                }
                grid->addLayout(createField(row, parent), line, column, 1, row.wide ? columnCount : 1);
                column += row.wide ? columnCount : 1;
                if (column >= columnCount) {
                    ++line;
                    column = 0;
                }
            }
            return grid;
        }

        QLayout* createLoan(const Details::Loan& loan, QWidget* parent) {
            auto* book = new QVBoxLayout;
            book->setSpacing(2);
            book->addWidget(createLabel(loan.title, parent));
            book->addWidget(createStyledLabel(loan.id, "caption", parent));
            QLabel* const since = createStyledLabel(loan.since, "secondary", parent);
            since->setWordWrap(false);

            auto* line = new QHBoxLayout;
            line->addLayout(book, 1);
            line->addWidget(since, 0, Qt::AlignTop);
            return line;
        }
    }

    DetailsPanel::DetailsPanel(QWidget* parent) : QScrollArea(parent) {
        setFixedWidth(panelWidth);
        setWidgetResizable(true);
        setFrameShape(QFrame::NoFrame);
        setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        viewport()->setAutoFillBackground(false);
        clear();
    }

    void DetailsPanel::showDetails(const Details& details) {
        auto* card = new QFrame;
        card->setProperty("card", true);
        auto* layout = new QVBoxLayout(card);
        layout->setContentsMargins(cardPadding, cardPadding, cardPadding, cardPadding);
        layout->setSpacing(cardSpacing);
        layout->addWidget(createCaption(card));

        if (!details.title.isEmpty()) {
            auto* heading = new QVBoxLayout;
            heading->setSpacing(2);
            QLabel* const title = createBoldLabel(details.title, card);
            QFont font = title->font();
            font.setPixelSize(titlePixelSize);
            title->setFont(font);
            heading->addWidget(title);
            if (!details.subtitle.isEmpty()) {
                heading->addWidget(createStyledLabel(details.subtitle, "secondary", card));
            }
            layout->addLayout(heading);
        }
        if (!details.rows.empty()) {
            layout->addLayout(createFields(details.rows, card));
        }
        if (!details.notice.isEmpty()) {
            QLabel* const notice = createLabel(details.notice, card);
            notice->setProperty("notice", true);
            layout->addWidget(notice);
        }
        if (!details.listTitle.isEmpty()) {
            layout->addWidget(createBoldLabel(details.listTitle, card));
        }
        for (const Details::Loan& loan : details.list) {
            layout->addLayout(createLoan(loan, card));
        }

        // Die Karte ist nur so hoch wie ihr Inhalt, darunter bleibt der Hintergrund frei.
        auto* content = new QWidget;
        content->setObjectName("detailsContent");
        auto* column = new QVBoxLayout(content);
        column->setContentsMargins({});
        column->addWidget(card);
        column->addStretch();

        // QScrollArea löscht dabei den alten Inhalt.
        setWidget(content);
    }

    void DetailsPanel::clear() {
        showDetails({});
    }
}
