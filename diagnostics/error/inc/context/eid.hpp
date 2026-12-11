#ifndef PRATT_PARSING_ERROR_EID_H
#define PRATT_PARSING_ERROR_EID_H

#include <cstdint>

#include "enums.hpp"

namespace pratt::diagnostics::error {
    namespace context {
        using ErrorID = std::uint16_t;
    }; // pratt::diagnostics::error::context
}; // pratt::diagnostics::error

namespace pratt::diagnostics::error {
    namespace context {

        constexpr ErrorID encodeErrorID(ErrorModule module, ErrorKind kind, std::uint8_t rest) {
            return (static_cast<ErrorID>(module) << 12) | (static_cast<ErrorID>(kind) << 8) | static_cast<ErrorID>(rest);
        }

        constexpr ErrorModule decodeErrorModule(ErrorID eid) {
            return static_cast<ErrorModule>((eid >> 12) & 0x0F);
        }

        constexpr ErrorKind decodeErrorKind(ErrorID eid) {
            return static_cast<ErrorKind>((eid >> 8) & 0x0F);
        }

        constexpr std::uint8_t decodeErrorRest(ErrorID eid) {
            return static_cast<std::uint8_t>(eid & 0xFF);
        }
    }; // pratt::diagnostics::error::context
}; // pratt::diagnostics::error

#endif