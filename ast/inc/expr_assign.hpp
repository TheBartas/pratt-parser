#ifndef PRATT_PARSING_AST_EXPR_ASSIGN_H
#define PRATT_PARSING_AST_EXPR_ASSIGN_H

#include <vector>

#include "expr.hpp"

namespace pratt::ast {
    namespace expr {
        class AssignExpr final : public BaseExpr {
            public:
                AssignExpr(                    
                    ASTNode _lVal,
                    ASTNode _rVal) : lVal{std::move(_lVal)}, rVal{std::move(_rVal)} {}

                void printExpr(const ASTPrintConfig& config) const override {
                    std::cout << config.open << "=" << config.space;
                    lVal->printExpr(config);
                    std::cout << config.space;
                    rVal->printExpr(config);
                    std::cout << config.close;
                }

            private:
                ASTNode lVal{};
                ASTNode rVal{};
        };
    }; // pratt::ast::expr
}; // pratt::ast


#endif