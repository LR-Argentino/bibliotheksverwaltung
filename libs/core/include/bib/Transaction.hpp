#ifndef BIBLIOTHEKSVERWALTUNG_TRANSACTION_HPP
#define BIBLIOTHEKSVERWALTUNG_TRANSACTION_HPP

#include <chrono>
#include <cstdint>
#include <string>

#include "bib/Id.hpp"
#include "bib/TransactionType.hpp"

namespace bib {
    struct Transaction {
        uint32_t id = noId;
        TransactionType type = TransactionType::Lend;
        uint32_t bookId = noId;
        uint32_t memberId = noId;
        std::chrono::sys_seconds timestamp{};
        std::string bookTitle;
        std::string memberName;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_TRANSACTION_HPP
