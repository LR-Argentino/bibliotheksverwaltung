#include "bib/app/BookDialog.hpp"

#include <cstddef>

#include <QLineEdit>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QSpinBox>

#include "bib/Book.hpp"
#include "bib/FieldLimits.hpp"
#include "bib/IdFormat.hpp"
#include "bib/LibraryService.hpp"
#include "bib/app/StringConversion.hpp"

namespace bib::app {
    namespace {
        // 13 Ziffern und 4 Bindestriche.
        constexpr std::size_t maxIsbnInputLength = 17;
        constexpr int yearFieldWidth = 120;

        // QSpinBox meldet nur fertige Jahre. Über sein Textfeld erfährt der Dialog auch von "19".
        class YearField : public QSpinBox {
        public:
            using QSpinBox::QSpinBox;
            using QSpinBox::lineEdit;
        };
    }

    BookDialog::BookDialog(const LibraryService& service, int currentYear, QWidget* parent)
        : FormDialog("Neues Buch", "Buch-ID", parent), service_(service) {
        title_ = addTextField("title", "Titel *", maxTitleLength);
        author_ = addTextField("author", "Autor *", maxAuthorLength);
        isbn_ = addTextField("isbn", "ISBN *", maxIsbnInputLength);
        isbn_->setPlaceholderText("978-…");
        isbn_->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9X-]*"), isbn_));

        auto* year = new YearField(this);
        year->setRange(minYear, currentYear);
        year->setValue(currentYear);
        year->setFixedWidth(yearFieldWidth);
        addField("year", "Erscheinungsjahr *", year);
        const auto yearEdited = [this] { fieldEdited("year"); };
        connect(year->lineEdit(), &QLineEdit::textEdited, this, yearEdited);
        connect(year, &QSpinBox::valueChanged, this, yearEdited);
        connect(year, &QSpinBox::editingFinished, this, yearEdited);
        year_ = year;

        BookDialog::validateFields();
    }

    BookDialog::BookDialog(const LibraryService& service, int currentYear, const Book& book, QWidget* parent)
        : BookDialog(service, currentYear, parent) {
        const QString id = toQString(formatBookId(book.id()));
        setWindowTitle("Buch bearbeiten – " + id);
        setId(id);
        setStoredText(*title_, book.title());
        setStoredText(*author_, book.author());
        setStoredText(*isbn_, book.isbn());
        year_->setValue(book.year());
        BookDialog::validateFields();
    }

    void BookDialog::validateFields() {
        const auto validated = service_.validateBook(input());
        showValidation(validated.ok(), validated.fieldErrors());
    }

    BookInput BookDialog::input() const {
        return {
            .isbn = toStdString(isbn_->text()),
            .title = toStdString(title_->text()),
            .author = toStdString(author_->text()),
            // Der Text statt value(), sonst gälte bei einem halb getippten Jahr noch das alte.
            .year = toStdString(year_->cleanText()),
        };
    }
}
