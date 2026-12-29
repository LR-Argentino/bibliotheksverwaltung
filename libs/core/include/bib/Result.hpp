#ifndef BIBLIOTHEKSVERWALTUNG_RESULT_HPP
#define BIBLIOTHEKSVERWALTUNG_RESULT_HPP

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "bib/ErrorCode.hpp"
#include "bib/FieldError.hpp"

namespace bib {
    template <typename T>
    class Result {
    public:
        static Result success(T value) {
            return Result(ErrorCode::Ok, "", {}, std::move(value));
        }

        static Result failure(ErrorCode code, std::string message, std::vector<FieldError> fieldErrors = {}) {
            if (code == ErrorCode::Ok) {
                code = ErrorCode::InternalError;
            }
            return Result(code, std::move(message), std::move(fieldErrors), std::nullopt);
        }

        bool ok() const { return code_ == ErrorCode::Ok; }
        ErrorCode code() const { return code_; }
        const std::string& message() const { return message_; }
        const std::vector<FieldError>& fieldErrors() const { return fieldErrors_; }
        const std::optional<T>& value() const { return value_; }

    private:
        Result(ErrorCode code, std::string message, std::vector<FieldError> fieldErrors, std::optional<T> value)
            : code_(code),
              message_(std::move(message)),
              fieldErrors_(std::move(fieldErrors)),
              value_(std::move(value)) {}

        ErrorCode code_;
        std::string message_;
        std::vector<FieldError> fieldErrors_;
        std::optional<T> value_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_RESULT_HPP
