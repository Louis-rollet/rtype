set(FLATBUFFERS_BUILD_TESTS OFF)

set(ENABLE_ZLIB OFF CACHE BOOL "Disable zlib")

CPMAddPackage(
    NAME bson
    URL https://github.com/mongodb/mongo-c-driver/releases/download/1.29.1/mongo-c-driver-1.29.1.tar.gz
    PATCHES bson.patch
)

set(BSON_SOURCE_INCLUDE_DIR "${bson_SOURCE_DIR}/src/libbson/src"
                            CACHE STRING "BSON source include directory")
set(BSON_BINARY_INCLUDE_DIR "${bson_BINARY_DIR}/src/libbson/src"
                            CACHE STRING "BSON binary include directory")
set(BSON_INCLUDE_DIR "${BSON_SOURCE_INCLUDE_DIR};${BSON_BINARY_INCLUDE_DIR}"
                     CACHE INTERNAL "BSON include directory")

unset(FLATBUFFERS_BUILD_TESTS)

CPMAddPackage(
    NAME reflectcpp
    # Use a source archive over a shallow git clone as this one has a lot of
    # submodules
    URL https://github.com/getml/reflect-cpp/archive/refs/tags/v0.15.0.zip
    PATCHES reflectcpp.patch
    OPTIONS
        REFLECTCPP_BUILD_SHARED OFF
        REFLECTCPP_USE_VCPKG ON
        REFLECTCPP_JSON OFF
        REFLECTCPP_BSON ON
)

set(REFLECTCPP_INCLUDE_DIR ${reflectcpp_SOURCE_DIR}/include CACHE INTERNAL "ReflectCPP include directory")
