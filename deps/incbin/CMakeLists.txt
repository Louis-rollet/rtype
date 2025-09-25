CPMAddPackage(
    NAME incbin
    URL https://github.com/graphitemaster/incbin/archive/refs/heads/main.zip
    VERSION 1.0.0
)

if (MSVC)
    add_executable(incbin_process "${incbin_SOURCE_DIR}/incbin.c")
    target_include_directories(incbin_process PUBLIC "${INCBIN_INCLUDE_DIR}")
endif()

set(INCBIN_INCLUDE_DIR "${incbin_SOURCE_DIR}" CACHE INTERNAL "Path to incbin include directory")
