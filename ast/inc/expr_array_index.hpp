#ifndef PRATT_PARSING_AST_EXPR_ARRAY_INDEX_H
#define PRATT_PARSING_AST_EXPR_ARRAY_INDEX_H

#include <vector>

#include "expr.hpp"

namespace pratt::ast {
    namespace expr {
        class ArrayIndexExpr final : public BaseExpr {
            public:
                ArrayIndexExpr(
                    ASTNode _arrIdentifier,                
                    std::vector<ASTNode> _elements) : arrIdentifier{std::move(_arrIdentifier)}, elements{std::move(_elements)} {}

                void printExpr(const ASTPrintConfig& config) const override {
                    arrIdentifier->printExpr(config);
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
                ASTNode arrIdentifier;
                std::vector<ASTNode> elements{};
        };
    }; // pratt::ast::expr
}; // pratt::ast


#endif