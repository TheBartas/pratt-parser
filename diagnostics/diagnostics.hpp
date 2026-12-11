#ifndef PRATT_PARSING_DIAGNOSTICS_H
#define PRATT_PARSING_DIAGNOSTICS_H

// =======================================
// ============== PRINTABLE ==============
// =======================================

#include "printable/inc/printable.hpp"

namespace pttprint = ::pratt::diagnostics::printable;

#define PRINT_TOKEN_STREAM(tokens) \
    pttprint::Printable::printStream(tokens, std::cout)

#define PRINT_TOKEN_STREAM_CONFIG(tokens, stream) \
    pttprint::Printable::printStream(tokens, stream)

#define PRINT_AST(ast) \
    pttprint::Printable::printAST(ast, {.open = "( ", .close = " )", .space = " "});

#define PRINT_AST_CONFIG(ast, config) \
    pttprint::Printable::printAST(ast, config);

// =======================================



// =======================================
// ================ ERROR ================
// =======================================

#include "error/inc/error.hpp"
#include "error/inc/error_codes.hpp"

namespace ptterr = ::pratt::diagnostics::error; // pratt error

#define THROW_ERROR(eid, sourceLocation, message, ...) \
    ptterr::Error::pttThrow(eid, sourceLocation, message __VA_OPT__(,) __VA_ARGS__)

// =======================================

#endif // PRATT_PARSING_DIAGNOSTICS_H