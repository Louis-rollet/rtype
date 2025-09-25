file(GLOB_RECURSE RTYPE_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

bboc_add_executable(rtype ${RTYPE_SOURCES})
