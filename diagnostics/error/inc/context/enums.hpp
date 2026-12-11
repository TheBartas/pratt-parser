#ifndef PRATT_PARSING_ERROR_CONTEXT_ENUMS_H
#define PRATT_PARSING_ERROR_CONTEXT_ENUMS_H

#include <cstdint>

namespace pratt::diagnostics::error {
    namespace context {
        enum class ErrorModule : std::uint8_t {
            Lexer = 0x0,
            Parser = 0x1,
            AST = 0x2,
            SemanticAnalyzer = 0x3,
            Interpreter = 0x4,
            CompilationHandler = 0x5,
            InternalFailure = 0xF
        };

        enum class ErrorKind : std::uint8_t {
            UnexpectedInput = 0x0,
            InvalidFormat = 0x1,
            Missing = 0x2,
            TypeMismatch = 0x3,
            OutOfRange = 0x4,
            AccessViolation = 0x5,
            InvalidState = 0x6,
            ResourceError = 0x7,
            Unsupported = 0x8,
            Duplicate = 0x9,
            Initialization = 0xA,
            NotFound = 0xB,
            Empty = 0xC,
            InternalFailure = 0xF
        };
    }; // pratt::diagnostics::error::context
}; // pratt::diagnostics::error

#endif