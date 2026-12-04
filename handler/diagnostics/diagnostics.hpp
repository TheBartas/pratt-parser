#ifndef PRATT_PARSING_DIAGNOSTICS_H
#define PRATT_PARSING_DIAGNOSTICS_H

#include "error/inc/error.hpp"

namespace ptterr = ::pratt::handler::diagnostics::error; // pratt error

#define LEXER_ERROR(sourceLocation, message, ...) \
    ptterr::Error::cThrow<ptterr::LexerException>(0x001A, sourceLocation, message __VA_OPT__(,) __VA_ARGS__)

#define PARSER_ERROR(sourceLocation, message, ...) \
    ptterr::Error::cThrow<ptterr::ParserException>(0x002A, sourceLocation, message __VA_OPT__(,) __VA_ARGS__)

#endif