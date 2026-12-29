#ifndef BIBLIOTHEKSVERWALTUNG_ERRORCODE_HPP
#define BIBLIOTHEKSVERWALTUNG_ERRORCODE_HPP

namespace bib {
    enum class ErrorCode {
        Ok,
        InvalidInput,
        NotFound,
        BookNotAvailable,
        BookNotLent,
        HasOpenLoans,
        StorageError,
        CorruptFile,
        InternalError
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_ERRORCODE_HPP
