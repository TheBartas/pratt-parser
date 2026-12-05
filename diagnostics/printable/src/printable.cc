#include "printable.hpp"

namespace pratt::diagnostics {
    namespace printable {
        // public
        void Printable::printStream(
            const std::vector<AToken>& tokens,
            std::ostream& out
        ) {
            out << "====== TOKENS ======" << std::endl;
            for (const auto& token : tokens) {
                out << "[ " << Printable::getTokenName(token.getType()) << " ]"    
                    << " \""
                    << token.getLexeme()
                    << "\"" << std::endl;
            }
            out << "====================" << std::endl;
        } 

        void Printable::printAST(const AExpr& root, const ASTPrintConfig& config) {
            root.printExpr(config);
            std::cout << std::endl;
        }
    }; // pratt::diagnostics::printable
}; // pratt::diagnostics