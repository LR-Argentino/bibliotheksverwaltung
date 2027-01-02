#ifndef BIBLIOTHEKSVERWALTUNG_MEMBERVIEW_HPP
#define BIBLIOTHEKSVERWALTUNG_MEMBERVIEW_HPP

#include "bib/app/RecordView.hpp"

namespace bib {
    class LibraryService;
}

namespace bib::app {
    class MemberTableModel;

    // Ansicht "Ausleihende".
    class MemberView final : public RecordView {
        Q_OBJECT

    public:
        // service muss länger leben als die Ansicht.
        explicit MemberView(LibraryService& service, QWidget* parent = nullptr);

        void onAdd() override;
        void onEdit() override;
        void onDelete() override;

    private:
        void loadItems(const std::string& query) override;
        std::uint32_t idAt(int row) const override;
        Details detailsAt(int row) const override;

        LibraryService& service_;
        MemberTableModel* model_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_MEMBERVIEW_HPP
