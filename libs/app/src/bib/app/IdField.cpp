#include "bib/app/IdField.hpp"

#include <QLabel>
#include <QLineEdit>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QVBoxLayout>

#include "bib/IdFormat.hpp"
#include "bib/Result.hpp"
#include "bib/app/FieldMarking.hpp"
#include "bib/app/StringConversion.hpp"

namespace bib::app {
    namespace {
        // Präfix und 10 Ziffern, so viele hat die größte 32-Bit-Zahl.
        constexpr int maxIdInputLength = 12;

        // Links vom | steht die passende ID, rechts davon das falsche Präfix. Auch das muss sich tippen lassen,
        // sonst gäbe es nichts zu melden. Was noch nicht ganz passt, z. B. "B-0", gilt als unvollständig.
        constexpr auto bookIdPattern = "(?:[Bb]-)?0*[1-9][0-9]*|[Aa]-[0-9]*";
        constexpr auto memberIdPattern = "(?:[Aa]-)?0*[1-9][0-9]*|[Bb]-[0-9]*";

        Result<std::uint32_t> parse(IdField::Kind kind, const QLineEdit& editor) {
            const std::string text = toStdString(editor.text());
            return kind == IdField::Kind::Book ? parseBookId(text) : parseMemberId(text);
        }
    }

    IdField::IdField(Kind kind, const QString& name, QWidget* parent)
        : QWidget(parent),
          kind_(kind),
          editor_(new QLineEdit(this)),
          error_(createErrorLabel(name + "Error", this)) {
        const bool isBook = kind == Kind::Book;
        editor_->setObjectName(name);
        editor_->setPlaceholderText(isBook ? "B-…" : "A-…");
        editor_->setMaxLength(maxIdInputLength);
        editor_->setValidator(new QRegularExpressionValidator(
            QRegularExpression(isBook ? bookIdPattern : memberIdPattern), editor_));

        auto* caption = new QLabel(isBook ? "Buch-ID" : "Ausweis-Nr.", this);
        caption->setProperty("textStyle", "secondary");
        caption->setBuddy(editor_);
        setFocusProxy(editor_);

        auto* layout = new QVBoxLayout(this);
        layout->setContentsMargins({});
        layout->addWidget(caption);
        layout->addWidget(editor_);
        layout->addWidget(error_);

        connect(editor_, &QLineEdit::textChanged, this, &IdField::onTextChanged);
    }

    std::optional<std::uint32_t> IdField::id() const {
        return parse(kind_, *editor_).value();
    }

    std::optional<std::uint32_t> IdField::requireId() {
        const auto parsed = parse(kind_, *editor_);
        showError(toQString(parsed.message()));
        return parsed.value();
    }

    void IdField::clear() {
        editor_->clear();
    }

    void IdField::onTextChanged() {
        // Eine halb getippte ID ist noch kein Fehler.
        showError(editor_->hasAcceptableInput() ? toQString(parse(kind_, *editor_).message()) : QString());
        emit changed();
    }

    void IdField::showError(const QString& message) {
        setMarked(*editor_, !message.isEmpty());
        error_->setText(message);
        error_->setVisible(!message.isEmpty());
    }
}
