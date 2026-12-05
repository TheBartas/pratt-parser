file(GLOB_RECURSE PRINTABLE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc"
)

add_library(DiagnosticsPrintable STATIC
    ${PRINTABLE_SOURCES}
)

target_include_directories(DiagnosticsPrintable PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_link_libraries(DiagnosticsPrintable
    PUBLIC
        Token
        AST
)