set(LUAU_BUILD_TESTS OFF)
set(LUAU_BUILD_WEB OFF)
set(LUAU_BUILD_CLI OFF)
set(LUAU_STATIC_CRT ON)

CPMAddPackage(
    NAME luau
    URL https://github.com/luau-lang/luau/archive/refs/tags/0.655.zip
    VERSION 0.655
)

get_target_property(LUAU_COMPILER_INCLUDE_DIR Luau.Compiler INCLUDE_DIRECTORIES)
set(LUAU_COMPILER_INCLUDE_DIR "${LUAU_COMPILER_INCLUDE_DIR}"
                              CACHE PATH "Path to Luau compiler include directory")
get_target_property(LUAU_VM_INCLUDE_DIR       Luau.VM       INCLUDE_DIRECTORIES)
set(LUAU_VM_INCLUDE_DIR "${LUAU_VM_INCLUDE_DIR}"
                        CACHE PATH "Path to Luau VM include directory")

set(LUAU_INCLUDE_DIR "${LUAU_COMPILER_INCLUDE_DIR};${LUAU_VM_INCLUDE_DIR}"
                      CACHE INTERNAL "Path to Luau include directory")

unset(LUAU_BUILD_TESTS)
unset(LUAU_BUILD_WEB)
unset(LUAU_BUILD_CLI)
unset(LUAU_STATIC_CRT)
