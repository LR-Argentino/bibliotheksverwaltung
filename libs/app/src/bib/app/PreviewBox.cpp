#include "bib/app/PreviewBox.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QStyle>
#include <QVBoxLayout>

#include "bib/app/Badge.hpp"
#include "bib/app/RecordText.hpp"

namespace bib::app {
    namespace {
        QLabel* createLabel(QWidget* parent) {
            auto* label = new QLabel(parent);
            // Sonst würde Qt einen Buchtitel wie "<b>Momo</b>" als HTML deuten.
            label->setTextFormat(Qt::PlainText);
            return label;
        }
    }

    PreviewBox::PreviewBox(QWidget* parent)
        : QFrame(parent), title_(createLabel(this)), text_(createLabel(this)), status_(createBadge(this)) {
        text_->setObjectName("text");
        text_->setProperty("textStyle", "secondary");
        QFont bold = title_->font();
        bold.setBold(true);
        title_->setFont(bold);
        title_->setWordWrap(true);
        text_->setWordWrap(true);

        auto* texts = new QVBoxLayout;
        texts->addWidget(title_);
        texts->addWidget(text_);
        auto* layout = new QHBoxLayout(this);
        layout->addLayout(texts, 1);
        layout->addWidget(status_, 0, Qt::AlignVCenter);

        showContent(std::nullopt);
    }

    void PreviewBox::showContent(const std::optional<Content>& content) {
        setVisible(content.has_value());
        if (!content) {
            return;
        }
        title_->setText(content->title);
        text_->setText(content->text);
        // Bei einem ausgeliehenen Buch sagt schon der Text, an wen. Dann wird die ganze Fläche farbig.
        const bool isLent = content->status == BookStatus::Lent;
        const bool isAvailable = content->status == BookStatus::Available;
        setProperty("lent", isLent);
        // Qt wertet das Stylesheet nach einer geänderten Property nicht von selbst neu aus.
        for (QWidget* widget : {static_cast<QWidget*>(this), static_cast<QWidget*>(text_)}) {
            widget->style()->unpolish(widget);
            widget->style()->polish(widget);
        }
        status_->setVisible(isAvailable);
        if (isAvailable) {
            showBadge(*status_, Badge::Available, statusText(BookStatus::Available));
        }
    }
}
