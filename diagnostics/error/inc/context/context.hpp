#ifndef PRATT_PARSING_ERROR_CONTEXT_H
#define PRATT_PARSING_ERROR_CONTEXT_H

#include <string>

namespace pratt::handler::diagnostics::error {
    namespace context {
        struct SourceLocation {
            std::string file{};
            std::size_t line{};
            std::size_t column{};
        };
    }
}; // pratt::handler::diagnostics::error

#endif