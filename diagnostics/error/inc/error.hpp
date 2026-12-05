#ifndef PRATT_PARSING_ERROR_H
#define PRATT_PARSING_ERROR_H

#include <stdexcept>
#include <format>
#include <cstdint>

#include "context/context.hpp"
#include "error_types.hpp"

namespace pratt::handler::diagnostics {
    namespace error {
        class Error final {
            private:
                template<typename... Args> 
                static std::string buildMessage(
                    std::uint16_t EID,
                    const context::SourceLocation& sourceLocation, 
                    const std::string& message, 
                    Args&&... args
                ) {
                    return std::format(
                        "[{}:{}:{}] [{}/] [Error] {}\n",
                        sourceLocation.file,
                        sourceLocation.line,
                        sourceLocation.column,
                        std::format("0x{:04X}", EID),
                        std::vformat(
                            message,
                            std::make_format_args(args...)
                        )
                    ); 
                }

            public:

                template<typename Exception, typename... Args>
                static void cThrow(
                    std::uint16_t EID,
                    const context::SourceLocation& sourceLocation,
                    const std::string& message,
                    Args&&... args
                ) {
                    throw Exception(buildMessage(EID, sourceLocation, message, std::forward<Args>(args)...));
                }

        };
    }; // pratt::handler::diagnostics::error
}; // pratt::handler::diagnostics

#endif