cmake_minimum_required(VERSION 3.25)

project(
    ScriptingPOC
    LANGUAGES CXX
)

set(BUILD_SHARED_LIBS OFF)

include(cmake/get_cpm.cmake)

CPMAddPackage(
    NAME luau
    URL https://github.com/luau-lang/luau/archive/refs/tags/0.655.zip
    VERSION 0.655
)

add_executable(ScriptingPOC src/Main.cpp)
target_link_libraries(ScriptingPOC Luau.Compiler Luau.VM)
