add_subdirectory(error)
add_subdirectory(printable)

add_library(Diagnostics INTERFACE)

target_link_libraries(Diagnostics INTERFACE
    DiagnosticsError
    DiagnosticsPrintable
)

target_include_directories(Diagnostics INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)