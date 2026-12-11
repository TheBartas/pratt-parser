#ifndef PRATT_PARSING_ERROR_CONTEXT_SOURCE_LOCATION_H
#define PRATT_PARSING_ERROR_CONTEXT_SOURCE_LOCATION_H

#include <string>

namespace pratt::diagnostics::error {
    namespace context {
        struct SourceLocation {
            std::string file{};
            std::size_t line{};
            std::size_t column{};
        };
    }; // pratt::diagnostics::error::context
}; // pratt::diagnostics::error

#endif