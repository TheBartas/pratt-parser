#ifndef PRATT_PARSING_ERROR_H
#define PRATT_PARSING_ERROR_H

#include <stdexcept>
#include <format>
#include <string_view>

#include "context/source_location.hpp"
#include "context/eid.hpp"
#include "error_types.hpp"


namespace pratt::diagnostics {
    namespace error {
        class Error final {
            private:
                template<typename... Args> 
                static std::string buildMessage(
                    context::ErrorID eid,
                    const context::SourceLocation& sourceLocation, 
                    const std::string& message, 
                    Args&&... args
                ) {
                    return std::format(
                        "[{}:{}:{}] [Error]:[{}]:[{}]:[{}] {}\n",
                        sourceLocation.file,
                        sourceLocation.line,
                        sourceLocation.column,
                        std::format("0x{:04X}", eid),
                        enumErrorModuleToString(eid),
                        enumErrorKindToString(eid),
                        std::vformat(
                            message,
                            std::make_format_args(args...)
                        )
                    ); 
                }

                static constexpr std::string_view enumErrorModuleToString(context::ErrorID eid) {
                    switch (context::decodeErrorModule(eid)) {
                        case context::ErrorModule::Lexer: return "Lexer";
                    }

                    return "Unknown Module";
                }

                static constexpr std::string_view enumErrorKindToString(context::ErrorID eid) {
                    switch (context::decodeErrorKind(eid)) {
                        case context::ErrorKind::UnexpectedInput: return "UnexpectedInput";
                    }

                    return "Unknown Error Kind";
                }

            public:

                template<typename... Args>
                static void pttThrow(
                    context::ErrorID eid,
                    const context::SourceLocation& sourceLocation,
                    const std::string& message,
                    Args&&... args
                ) {
                    std::string msg = buildMessage(eid, sourceLocation, message, std::forward<Args>(args)...);

                    switch (context::decodeErrorModule(eid)) {
                        case context::ErrorModule::Lexer: throw LexerException(msg);
                        case context::ErrorModule::Parser: throw ParserException(msg);
                        // rest of the exceptions will be added after module implementation
                    }

                    throw InternalException(std::format(
                        "[{}:{}:{}] [InternalError] The entered code does not match any code registered in the system.\n",
                        sourceLocation.file,
                        sourceLocation.line,
                        sourceLocation.column
                    ));
                }

        };
    }; // pratt::diagnostics::error
}; // pratt::diagnostics

#endif