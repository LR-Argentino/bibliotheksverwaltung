#include "bib/app/BookView.hpp"

#include <utility>

#include <QComboBox>
#include <QHeaderView>

#include "bib/Book.hpp"
#include "bib/IdFormat.hpp"
#include "bib/LibraryService.hpp"
#include "bib/LocalTime.hpp"
#include "bib/app/BookDialog.hpp"
#include "bib/app/BookTableModel.hpp"
#include "bib/app/MessageDialogs.hpp"
#include "bib/app/RecordText.hpp"
#include "bib/app/SortableTable.hpp"
#include "bib/app/StringConversion.hpp"

namespace bib::app {
    namespace {
        using Column = BookTableModel::Column;

        constexpr int isbnColumnWidth = 128;
        constexpr int yearColumnWidth = 62;
        constexpr int statusColumnWidth = 116;
        constexpr int idColumnWidth = 88;
    }

    BookView::BookView(LibraryService& service, Clock clock, QWidget* parent)
        : RecordView({.title = "Bücher",
                      .addButton = "Neues Buch",
                      .searchHint = "Titel, Autor, ISBN oder Buch-ID …"},
                     parent),
          service_(service),
          clock_(std::move(clock)),
          model_(new BookTableModel(this)) {
        QHeaderView& header = *createTable(model_).horizontalHeader();
        header.setSectionResizeMode(static_cast<int>(Column::Title), QHeaderView::Stretch);
        header.setSectionResizeMode(static_cast<int>(Column::Author), QHeaderView::Stretch);
        header.resizeSection(static_cast<int>(Column::Id), idColumnWidth);
        header.resizeSection(static_cast<int>(Column::Isbn), isbnColumnWidth);
        header.resizeSection(static_cast<int>(Column::Year), yearColumnWidth);
        header.resizeSection(static_cast<int>(Column::Status), statusColumnWidth);

        // Jeder Eintrag trägt seinen Status als Wert. "Alle" hat keinen.
        auto* filter = new QComboBox(this);
        filter->setObjectName("statusFilter");
        filter->addItem("Alle");
        filter->addItem("Verfügbar", QVariant::fromValue(BookStatus::Available));
        filter->addItem("Ausgeliehen", QVariant::fromValue(BookStatus::Lent));
        addFilter("Status", filter);
        connect(filter, &QComboBox::currentIndexChanged, this, [this, filter] {
            const QVariant chosen = filter->currentData();
            onFilterChanged(chosen.isValid() ? std::optional(chosen.value<BookStatus>()) : std::nullopt);
        });

        refresh();
    }

    void BookView::onFilterChanged(std::optional<BookStatus> status) {
        status_ = status;
        refresh();
    }

    void BookView::onAdd() {
        BookDialog dialog(service_, currentYear(), this);
        // Nach einem Fehler öffnet sich derselbe Dialog wieder, damit die Eingabe nicht verloren geht.
        while (dialog.exec() == QDialog::Accepted) {
            const auto added = service_.addBook(dialog.input());
            if (added.ok()) {
                finishChange(added.value()->id());
                return;
            }
            showFailure(this, "Neues Buch", added);
        }
    }

    void BookView::onEdit() {
        const std::optional<int> row = selectedRow();
        if (!row) {
            return;
        }
        const Book book = model_->itemAt(*row);
        BookDialog dialog(service_, currentYear(), book, this);
        while (dialog.exec() == QDialog::Accepted) {
            const auto updated = service_.updateBook(book.id(), dialog.input());
            if (updated.ok()) {
                finishChange(book.id());
                return;
            }
            showFailure(this, "Buch bearbeiten", updated);
        }
    }

    void BookView::onDelete() {
        const std::optional<int> row = selectedRow();
        if (!row) {
            return;
        }
        const Book book = model_->itemAt(*row);
        const QString explanation = "‚" + toQString(book.title()) + "‘ (" + toQString(formatBookId(book.id()))
                                    + ") wird dauerhaft aus daten/buecher.dat entfernt. "
                                      "Das lässt sich nicht rückgängig machen.";
        if (!confirmDeletion(this, "Buch wirklich löschen?", explanation)) {
            return;
        }
        const auto deleted = service_.deleteBook(book.id());
        if (!deleted.ok()) {
            showFailure(this, "Löschen", deleted);
            return;
        }
        finishChange(std::nullopt);
    }

    void BookView::loadItems(const std::string& query) {
        const auto found = service_.searchBooks(query, status_);
        if (!found.ok()) {
            showFailure(this, "Suche", found);
            return;
        }
        model_->setItems(*found.value());
    }

    std::uint32_t BookView::idAt(int row) const {
        return model_->itemAt(row).id();
    }

    Details BookView::detailsAt(int row) const {
        const Book& book = model_->itemAt(row);
        return {
            .title = toQString(book.title()),
            .subtitle = toQString(book.author()),
            .rows = {{"Buch-ID", toQString(formatBookId(book.id()))},
                     {"Erscheinungsjahr", QString::number(book.year())},
                     {.label = "ISBN", .value = toQString(book.isbn()), .wide = true},
                     {.label = "Status", .value = statusText(book.status()), .badge = badgeFor(book.status())}},
            .notice = borrowerText(service_, book),
            .listTitle = {},
            .list = {},
        };
    }

    int BookView::currentYear() const {
        return static_cast<int>(localDate(clock_()).year());
    }
}
