#ifndef PRATT_PARSING_ERROR_TYPES_H
#define PRATT_PARSING_ERROR_TYPES_H

#include <stdexcept>

namespace pratt::diagnostics {
    namespace error {
        class PrattError : public std::runtime_error {
            public:
                explicit PrattError(const std::string& message)
                    : std::runtime_error(message) {};
        };

        class LexerException final : public PrattError {
            public:
                using PrattError::PrattError;
        };

        class ParserException final : public PrattError {
            public:
                using PrattError::PrattError;
        };

        class InterpreterException final : public PrattError {
            public:
                using PrattError::PrattError;
        };

        class InternalException final : public PrattError {
            public:
                using PrattError::PrattError;
        };
    }; // pratt::diagnostics::error
}; // pratt::diagnostics

#endif