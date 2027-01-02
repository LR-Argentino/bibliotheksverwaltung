#include "bib/app/RecordView.hpp"

#include <QAbstractItemModel>
#include <QHBoxLayout>
#include <QItemSelectionModel>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

#include "bib/FieldLimits.hpp"
#include "bib/app/Colors.hpp"
#include "bib/app/Heading.hpp"
#include "bib/app/Icons.hpp"
#include "bib/app/SortableTable.hpp"
#include "bib/app/StringConversion.hpp"
#include "bib/app/Theme.hpp"

namespace bib::app {
    namespace {
        constexpr int contentSpacing = 16;
    }

    RecordView::RecordView(const Texts& texts, QWidget* parent)
        : QWidget(parent),
          filterRow_(new QHBoxLayout),
          contentRow_(new QHBoxLayout),
          editButton_(new QPushButton("Bearbeiten", this)),
          deleteButton_(new QPushButton("Löschen", this)),
          details_(new DetailsPanel(this)) {
        auto* addButton = new QPushButton(texts.addButton, this);
        addButton->setObjectName("add");
        addButton->setIcon(createIcon(Icon::Add, colors::surface));
        setButtonStyle(*addButton, ButtonStyle::Primary);
        editButton_->setObjectName("edit");
        deleteButton_->setObjectName("delete");
        setButtonStyle(*deleteButton_, ButtonStyle::Danger);
        details_->setObjectName("details");

        auto* header = new QHBoxLayout;
        header->addWidget(createHeading(texts.title, this));
        header->addStretch();
        header->addWidget(addButton);
        header->addWidget(editButton_);
        header->addWidget(deleteButton_);

        auto* search = new QLineEdit(this);
        search->setObjectName("search");
        search->setPlaceholderText(texts.searchHint);
        search->setAccessibleName(texts.title + " durchsuchen");
        search->setMaxLength(static_cast<int>(maxSearchTermLength));
        search->setClearButtonEnabled(true);
        search->addAction(createIcon(Icon::Search, colors::captionText), QLineEdit::LeadingPosition);
        filterRow_->addWidget(search);

        contentRow_->setSpacing(contentSpacing);
        contentRow_->addWidget(details_);

        auto* layout = createPageLayout(this);
        layout->addLayout(header);
        layout->addLayout(filterRow_);
        layout->addLayout(contentRow_);

        connect(search, &QLineEdit::textChanged, this, &RecordView::onSearchChanged);
        connect(addButton, &QPushButton::clicked, this, [this] { onAdd(); });
        connect(editButton_, &QPushButton::clicked, this, [this] { onEdit(); });
        connect(deleteButton_, &QPushButton::clicked, this, [this] { onDelete(); });
    }

    void RecordView::onSearchChanged(const QString& text) {
        query_ = text;
        refresh();
    }

    void RecordView::refresh() {
        const std::optional<int> row = selectedRow();
        reload(row ? std::optional(idAt(*row)) : std::nullopt);
    }

    SortableTable& RecordView::createTable(QAbstractItemModel* model) {
        table_ = new SortableTable(*model, this);
        table_->setObjectName("table");
        // So lebt das Modell länger als die Tabelle, die es anzeigt.
        model->setParent(table_);
        contentRow_->insertWidget(0, table_);

        connect(table_->selectionModel(), &QItemSelectionModel::selectionChanged, this, [this] { showSelection(); });
        return *table_;
    }

    void RecordView::addFilter(const QString& label, QWidget* filter) {
        auto* caption = new QLabel(label, this);
        caption->setBuddy(filter);
        filterRow_->addWidget(caption);
        filterRow_->addWidget(filter);
    }

    std::optional<int> RecordView::selectedRow() const {
        return table_->selectedRow();
    }

    void RecordView::finishChange(std::optional<std::uint32_t> selectedId) {
        reload(selectedId);
        emit dataChanged();
    }

    void RecordView::reload(std::optional<std::uint32_t> selectedId) {
        loadItems(toStdString(query_));
        if (selectedId) {
            for (int row = 0; row < table_->model()->rowCount(); ++row) {
                if (idAt(row) == *selectedId) {
                    table_->selectModelRow(row);
                    break;
                }
            }
        }
        // Neue Daten löschen die Auswahl, ohne dass Qt selectionChanged meldet.
        showSelection();
    }

    void RecordView::showSelection() {
        const std::optional<int> row = selectedRow();
        editButton_->setEnabled(row.has_value());
        deleteButton_->setEnabled(row.has_value());
        if (row) {
            details_->showDetails(detailsAt(*row));
        } else {
            details_->clear();
        }
    }
}
