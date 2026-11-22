#ifndef PRATT_PARSING_AST_EXPR_ARRAY_H
#define PRATT_PARSING_AST_EXPR_ARRAY_H

#include <vector>

#include "expr.hpp"

namespace pratt::ast {
    namespace expr {
        class ArrayExpr final : public BaseExpr {
            public:
                ArrayExpr(                    
                    std::vector<ASTNode> _elements) : elements{std::move(_elements)} {}

                void printExpr(const ASTPrintConfig& config) const override {
                    std::cout << config.openArray;
                    
                    int idx{0};
                    for (const auto& el : elements) {
                        el->printExpr(config);
                        if (idx + 1 < elements.size()) std::cout << config.spBeArgs;
                        ++idx;
                    }

                    std::cout << config.closeArray;
                }

            private:
                std::vector<ASTNode> elements{};
        };
    }; // pratt::ast::expr
}; // pratt::ast


#endif