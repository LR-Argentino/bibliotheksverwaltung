#ifndef BIBLIOTHEKSVERWALTUNG_TRANSACTION_HPP
#define BIBLIOTHEKSVERWALTUNG_TRANSACTION_HPP

#include <chrono>
#include <cstdint>
#include <string>

#include "bib/TransactionType.hpp"

namespace bib {
    struct Transaction {
        uint32_t id = 0;
        TransactionType type = TransactionType::Lend;
        uint32_t bookId = 0;
        uint32_t memberId = 0;
        std::chrono::sys_seconds timestamp{};
        std::string bookTitle;
        std::string memberName;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_TRANSACTION_HPP
