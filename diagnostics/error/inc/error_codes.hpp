#ifndef PRATT_PARSING_ERROR_CODES_H
#define PRATT_PARSING_ERROR_CODES_H

#include <cstdint>

#include "context/eid.hpp"

namespace pratt::diagnostics::error {
    namespace codes {
        namespace lexer {
            constexpr context::ErrorID UNEXPECTED_CHARACTER = context::encodeErrorID(context::ErrorModule::Lexer, context::ErrorKind::UnexpectedInput, 0x01);
            constexpr context::ErrorID INVALID_FLOAT_TOKEN = context::encodeErrorID(context::ErrorModule::Lexer, context::ErrorKind::InvalidFormat, 0x01);
            constexpr context::ErrorID INVALID_IDENTIFIER_TOKEN = context::encodeErrorID(context::ErrorModule::Lexer, context::ErrorKind::InvalidFormat, 0x02);
            constexpr context::ErrorID UNTERMINATED_STRING_LITERAL = context::encodeErrorID(context::ErrorModule::Lexer, context::ErrorKind::Missing, 0x01);
            constexpr context::ErrorID EMPTY_FILE = context::encodeErrorID(context::ErrorModule::Lexer, context::ErrorKind::Empty, 0x02); // Temporary solution, remove it after implementing CompilationHandler
        }; // lexer

        namespace compilation {
            constexpr context::ErrorID EMPTY_FILE = context::encodeErrorID(context::ErrorModule::CompilationHandler, context::ErrorKind::Empty, 0x02);
        }; // compilation
    }; // pratt::diagnostics::error::codes
}; // pratt::diagnostics::error

#endif