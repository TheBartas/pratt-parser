#ifndef PRATT_PARSING_PRINTABLE_H
#define PRATT_PARSING_PRINTABEL_H

#include <iostream>
#include <vector>

#include "token.hpp"
#include "ast.hpp"

namespace pratt::diagnostics {
    using AToken = ::pratt::token::Token;
    using ATokenType = ::pratt::token::TokenType;
    using AExpr = ::pratt::ast::expr::Expr;
    using ASTPrintConfig = ::pratt::ast::context::ASTPrintableContextCfg;
}; // pratt::debug

namespace pratt::diagnostics {
    namespace printable {
        class Printable final {
            public:
                static void printStream(const std::vector<AToken>&, std::ostream&);
                static void printAST(const AExpr&, const ASTPrintConfig&);

            private:
                static constexpr std::string_view getTokenName(ATokenType type) noexcept {
                    switch(type) {
                        case ATokenType::UNEXPECTED: return "UNEXPECTED";
                        case ATokenType::EoF: return "EoF";
                        case ATokenType::IDENTIFIER: return "IDENTIFIER";
                        case ATokenType::FLOAT: return "FLOAT";
                        case ATokenType::INT: return "INT";
                        case ATokenType::EQUAL: return "EQUAL";
                        case ATokenType::PLUS: return "PLUS";
                        case ATokenType::MINUS: return "MINUS";
                        case ATokenType::ASTERISK: return "ASTERISK";
                        case ATokenType::SLASH: return "SLASH";
                        case ATokenType::ROUND_BRACKET_OPEN: return "ROUND_BRACKET_OPEN";
                        case ATokenType::ROUND_BRACKET_CLOSE: return "ROUND_BRACKET_CLOSE";
                        case ATokenType::SQUARE_BRACKET_OPEN: return "SQUARE_BRACKET_OPEN";
                        case ATokenType::SQUARE_BRACKET_CLOSE: return "SQUARE_BRACKET_CLOSE";
                        case ATokenType::COMMA: return "COMMA";
                        case ATokenType::SEMICOLON: return "SEMICOLON";
                    }
                    return "UNKNOWN";
                }
        };
    }; // pratt::diagnostics::printable
}; // pratt::diagnostics

#endif