#ifndef BIBLIOTHEKSVERWALTUNG_TRANSACTIONTABLE_HPP
#define BIBLIOTHEKSVERWALTUNG_TRANSACTIONTABLE_HPP

#include <vector>

#include "bib/Transaction.hpp"
#include "bib/app/SortableTable.hpp"

namespace bib::app {
    class TransactionTableModel;

    // Tabelle der Vorgänge eines Tages, der neueste steht oben.
    class TransactionTable final : public SortableTable {
        Q_OBJECT

    public:
        explicit TransactionTable(QWidget* parent = nullptr);

        // Erwartet die Vorgänge in zeitlicher Reihenfolge, wie LibraryService sie liefert.
        void showTransactions(std::vector<Transaction> transactions);

    private:
        TransactionTable(TransactionTableModel* model, QWidget* parent);

        TransactionTableModel* model_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_TRANSACTIONTABLE_HPP
