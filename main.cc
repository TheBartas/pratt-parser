#include <memory>

#include <lexer.hpp>
#include <parser.hpp>
#include <ast.hpp>
#include <diagnostics.hpp>

int main() {
    // Aliases
    using ALexer = ::pratt::lexer::Lexer;
    using ASTNode = ::pratt::ast::expr::Expr;
    using AConfig = ::pratt::ast::context::ASTPrintableContextCfg;

    // Examples
    std::string ex1 = "(4 + 5) * 5 / var;"; // ( / ( * ( + 4 5 ) 5 ) var )
    std::string ex2 = "(4 * (var - 34) / 5 + 2)"; // + ( / ( * ( - ( var 34 ) ) 4 ) 5 ) 2
    std::string ex3 = "-3";
    std::string ex4 = "- 3";
    std::string ex5 = "-3 * 5";
    std::string ex6 = "(-3) + 4 * 6 -4";
    std::string ex7 = "pow(arg1, arg2)";
    std::string ex8 = "(4 + 3) * 4";
    std::string ex9 = "4 + 3 5"; // throws an error
    std::string ex10 = "var = 4 * 7";
    std::string ex11 = "a + pow(factor, N + 1)";
    std::string ex12 = "a = (4 + 5) * log10(X)";
    std::string ex13 = "a = 6; b = 34";
    std::string ex14 = "a = [cos(alpha) * factor, N, fun(ADD, args), a, b]";
    std::string ex15 = "a = [5 * 6, 5, 6]";
    std::string ex16 = "a = array[N*cos(alpha) + factor]";
    std::string ex17 = "array[N, n] = fac*2 - L";
    std::string ex18 = "array[i*2] = el";
    std::string ex19 = "te#st = 32;";
    std::string ex20 = "var1 = 5";
    std::string ex21 = " ";

    // Lexer
    ALexer lexer(std::string_view{ex21});

    try {
        const auto tokens = lexer.tokenize();
        PRINT_TOKEN_STREAM(tokens);
    } catch (const ::pratt::diagnostics::error::LexerException& e) {
        std::cout << e.what();
    } catch (const ::pratt::diagnostics::error::InternalException& e) {
        std::cout << e.what();
    }



    // // Example AST
    // const auto AST = ::pratt::ast::expr::BinaryExpr(
    //     "+",
    //     std::make_unique<::pratt::ast::expr::NumberExpr>("5"),
    //     std::make_unique<::pratt::ast::expr::BinaryExpr>(
    //         "*",
    //         std::make_unique<::pratt::ast::expr::NumberExpr>("3"),
    //         std::make_unique<::pratt::ast::expr::NumberExpr>("7")
    //     )
    // );
    // const AConfig cfg{.open = "{ ", .close = " }"};
    // PRINT_AST_CONFIG(AST, cfg);

    // // Parser
    // ::pratt::parser::Parser parser{tokens};
    // const std::unique_ptr<::pratt::ast::expr::Expr> AST_TEST = parser.parse();


    // const AConfig cfg2{.open = " ( ", .close = " ) ", .openFunListArgs = "(", .closeFunListArgs = ")"};
    // PRINT_AST_CONFIG(*AST_TEST, cfg2);
}