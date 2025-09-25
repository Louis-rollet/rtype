CPMAddPackage(
    NAME spdlog
    URL https://github.com/gabime/spdlog/archive/refs/tags/v1.15.0.zip
)

set(SPDLOG_INCLUDE_DIR "${spdlog_SOURCE_DIR}/include" CACHE INTERNAL "Path to spdlog include directory")
