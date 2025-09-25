CPMAddPackage(
        NAME zlib
        URL https://github.com/madler/zlib/archive/refs/tags/v1.3.1.zip
)

CPMAddPackage(
        NAME zstr
        URL https://github.com/mateidavid/zstr/archive/refs/tags/v1.0.7.zip
        PATCHES zstr.patch
)

set(ZLIB_INCLUDE_DIR ${zstr_SOURCE_DIR}/src CACHE INTERNAL "ZStr include directory")
