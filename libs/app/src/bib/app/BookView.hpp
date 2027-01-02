#ifndef BIBLIOTHEKSVERWALTUNG_BOOKVIEW_HPP
#define BIBLIOTHEKSVERWALTUNG_BOOKVIEW_HPP

#include <optional>

#include "bib/BookStatus.hpp"
#include "bib/Clock.hpp"
#include "bib/app/RecordView.hpp"

namespace bib {
    class LibraryService;
}

namespace bib::app {
    class BookTableModel;

    // Ansicht "Bücher".
    class BookView final : public RecordView {
        Q_OBJECT

    public:
        // service muss länger leben als die Ansicht.
        BookView(LibraryService& service, Clock clock, QWidget* parent = nullptr);

        // Ohne Wert gilt kein Statusfilter.
        void onFilterChanged(std::optional<BookStatus> status);
        void onAdd() override;
        void onEdit() override;
        void onDelete() override;

    private:
        void loadItems(const std::string& query) override;
        std::uint32_t idAt(int row) const override;
        Details detailsAt(int row) const override;

        int currentYear() const;

        LibraryService& service_;
        Clock clock_;
        BookTableModel* model_;
        std::optional<BookStatus> status_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_BOOKVIEW_HPP
