#ifndef PRATT_PARSING_DIAGNOSTICS_H
#define PRATT_PARSING_DIAGNOSTICS_H

// =======================================
// ============== PRINTABLE ==============
// =======================================

#include "printable/inc/printable.hpp"

#define PRINT_TOKEN_STREAM(tokens) \
    ::pratt::debug::printable::Printable::printStream(tokens, std::cout)

#define PRINT_TOKEN_STREAM_CONFIG(tokens, stream) \
    ::pratt::debug::printable::Printable::printStream(tokens, stream)

#define PRINT_AST(ast) \
    ::pratt::debug::printable::Printable::printAST(ast, {.open = "( ", .close = " )", .space = " "});

#define PRINT_AST_CONFIG(ast, config) \
    ::pratt::debug::printable::Printable::printAST(ast, config);

// =======================================



// =======================================
// ================ ERROR ================
// =======================================

#include "error/inc/error.hpp"

namespace ptterr = ::pratt::handler::diagnostics::error; // pratt error

#define LEXER_ERROR(sourceLocation, message, ...) \
    ptterr::Error::cThrow<ptterr::LexerException>(0x001A, sourceLocation, message __VA_OPT__(,) __VA_ARGS__)

#define PARSER_ERROR(sourceLocation, message, ...) \
    ptterr::Error::cThrow<ptterr::ParserException>(0x002A, sourceLocation, message __VA_OPT__(,) __VA_ARGS__)

// =======================================

#endif // PRATT_PARSING_DIAGNOSTICS_H