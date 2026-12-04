add_library(Handler STATIC
    diagnostics/error/src/error.cc
)

target_include_directories(Handler
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/diagnostics
)