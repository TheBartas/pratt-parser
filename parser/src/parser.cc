#include "parser.hpp"

namespace pratt::parser {
    // public
    Parser::Parser(const std::vector<AToken> _tokens)
        : tokens{std::move(_tokens)} {}

    ASTNode Parser::parse() {
        auto expr = Parser::parseExpression(NUD);

        
        // if (type == ATokenType::SEMICOLON) { std::cout<< "Token = " <<op.getLexeme() << std::endl; ++current; break;}; // [TODO:0x0003]

        if (Parser::peek().getType() != ATokenType::EoF) {
            std::string msg = "[Error] Unexpected token <" + std::string(Parser::peek().getLexeme()) + ">!";
            throw std::runtime_error(msg); // [TODO:0x0001]
        }

        return expr;
    }

    // private
    ASTNode Parser::parseExpression(std::uint16_t minBp) {
        ASTNode lhs = Parser::parsePrefix();
        
        while (true) {
            const auto& op = Parser::peek();
            const auto type = op.getType();

            if (const auto& postfixBp = Parser::postfixBindingPower(type)) {
                if (postfixBp->left < minBp) break;
                (void)Parser::advance();

                if (type == ATokenType::ROUND_BRACKET_OPEN) {
                    lhs = Parser::parseArgsOrElements<FunctionCallNode>(std::move(lhs), ATokenType::ROUND_BRACKET_CLOSE);
                }
                else if (op.isTypeOf(ATokenType::SQUARE_BRACKET_OPEN)) {
                    lhs = Parser::parseArgsOrElements<ArrayIndexNode>(std::move(lhs), ATokenType::SQUARE_BRACKET_CLOSE);
                }
                
                continue;
            }

            if (const auto& infixBp = Parser::infixBindingPower(type)) {
                if (infixBp->left < minBp) break;
                (void)Parser::advance();

                auto rhs = Parser::parseExpression(infixBp->right);

                if (op.isTypeOf(ATokenType::EQUAL)) {
                    lhs = std::make_unique<AssignNode>(std::move(lhs), std::move(rhs));
                }
                else {
                    lhs = std::make_unique<BinaryNode>(op.getLexeme(), std::move(lhs), std::move(rhs));
                }

                continue;
            }

            break;
        }
        return lhs;
    }

    ASTNode Parser::parsePrefix() {
        const auto& token = Parser::advance();
        switch (token.getType()) {
            case ATokenType::INT:
            case ATokenType::FLOAT:
                return std::make_unique<NumberNode>(token.getLexeme());
            case ATokenType::IDENTIFIER:
                return std::make_unique<IdentifierNode>(token.getLexeme());
            case ATokenType::ROUND_BRACKET_OPEN: {
                auto expr = Parser::parseExpression(NUD);

                if (Parser::peek().getType() != ATokenType::ROUND_BRACKET_CLOSE) throw std::runtime_error("[Error] Expected \")\"");

                (void)Parser::advance();
                return expr;
            }
            case ATokenType::SQUARE_BRACKET_OPEN: {
                std::vector<ASTNode> elements{};

                while (true) {
                    elements.emplace_back(Parser::parseExpression(NUD));
                    if (Parser::advance().isTypeOf(ATokenType::SQUARE_BRACKET_CLOSE)) break;
                }

                return std::make_unique<ArrayNode>(std::move(elements));
            }
            case ATokenType::MINUS: {
                const auto [_, r_bp] = Parser::prefixBindingPower(token.getType());
                auto expr = Parser::parseExpression(r_bp);

                return std::make_unique<UnaryNode>(token.getLexeme(), std::move(expr));
            }   
        }
        throw std::runtime_error("[Error] Bad token in <parsePrefix>!"); // [TODO:0x0001]
    }

    std::vector<ASTNode> Parser::parseArgsOrElements(ATokenType endToken) {
        std::vector<ASTNode> args{};
        while(true) {
            args.emplace_back(Parser::parseExpression(NUD));
            if (Parser::advance().isTypeOf(endToken)) break;
        }
        return args;
    }
}; // pratt::parser