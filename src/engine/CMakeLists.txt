file(GLOB_RECURSE BBOC_ENGINE_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

if (MSVC)
    set(BBOC_ENGINE_RESOURCE_INCLUDE_DIR "${CMAKE_CURRENT_BINARY_DIR}/incbin" CACHE STRING "Path to fake incbin library header")

    file(MAKE_DIRECTORY "${BBOC_ENGINE_RESOURCE_INCLUDE_DIR}")
    file(TOUCH "${BBOC_ENGINE_RESOURCE_INCLUDE_DIR}/incbin.h")
endif()

function(_bboc_preprocess_side target)
    if (MSVC)
        set(res_target ${target}_res)

        foreach (source_file ${ARGN})
            file(READ "${source_file}" source_file_contents)
            string(FIND "${source_file_contents}" "BBOC_RESOURCE" source_file_match)

            if (${source_file_match} EQUAL -1)
                continue()
            endif()

            string(REPLACE "${CMAKE_CURRENT_SOURCE_DIR}/" "" preprocessed_file "${source_file}")
            string(REGEX REPLACE "[.]cpp$" ".i" preprocessed_file "${preprocessed_file}")

            set(preprocessed_file_path "${CMAKE_CURRENT_BINARY_DIR}/${preprocessed_file}")
            get_filename_component(preprocessed_file_dir "${preprocessed_file_path}" DIRECTORY)
            file(MAKE_DIRECTORY "${preprocessed_file_dir}")

            message(STATUS "Resource declarations: ${source_file}")

            set(preprocessed_file_path "${CMAKE_CURRENT_BINARY_DIR}/${preprocessed_file}")
            get_filename_component(preprocessed_file_dir "${preprocessed_file_path}" DIRECTORY)
            file(MAKE_DIRECTORY "${preprocessed_file_dir}")

            message(STATUS "Resource declarations: ${source_file}")

            add_custom_command(
                OUTPUT "${preprocessed_file}"
                OUTPUT "${preprocessed_file}"
                COMMAND ${CMAKE_CXX_COMPILER} ${CMAKE_CXX_FLAGS} /std:c++20
                        /DBBOC_CLIENT /DBBOC_SERVER
                        /DBBOC_CLIENT /DBBOC_SERVER
                        $<$<CONFIG:DEBUG>:/DDEBUG>
                        /I "${BBOC_INCLUDE_ISOLATED_PATH}"
                        /I "${BBOC_ENGINE_RESOURCE_INCLUDE_DIR}"
                        /I "${SFML_INCLUDE_DIR}"
                        /I "${BSON_SOURCE_INCLUDE_DIR}" /I "${BSON_BINARY_INCLUDE_DIR}"
                        /I "${SPDLOG_INCLUDE_DIR}"
                        /I "${REFLECTCPP_INCLUDE_DIR}"
                        /I "${SFML_INCLUDE_DIR}"
                        /I "${BSON_SOURCE_INCLUDE_DIR}" /I "${BSON_BINARY_INCLUDE_DIR}"
                        /I "${SPDLOG_INCLUDE_DIR}"
                        /I "${REFLECTCPP_INCLUDE_DIR}"
                        /I "${LUAU_COMPILER_INCLUDE_DIR}" /I "${LUAU_VM_INCLUDE_DIR}"
                        /EP /P "/Fi${preprocessed_file}"
                        "${source_file}"
            )

            file(TO_NATIVE_PATH "${preprocessed_file}" preprocessed_file)
            file(TO_NATIVE_PATH "${preprocessed_file}" preprocessed_file)
            list(APPEND res_target_sources "${preprocessed_file}")
        endforeach()

        add_custom_target(
            ${res_target}
            DEPENDS ${res_target_sources}
            BYPRODUCTS ${CMAKE_CURRENT_BINARY_DIR}/res.c
            COMMAND incbin_process
                    -Ssnakecase
                    -p BBOC_RESOURCE_
                    "-I${BBOC_RESOURCE_DIR}"
                    "-I${CMAKE_CURRENT_BINARY_DIR}"
                    -o ${CMAKE_CURRENT_BINARY_DIR}/res.c
                    ${res_target_sources}
        )

        target_sources(${target} PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/res.c)

        unset(res_target_sources)
        unset(res_target)
    endif()
endfunction()

function(_bboc_add_side side)
    add_library(bboc_${side} STATIC ${BBOC_ENGINE_SOURCES})

    target_include_directories(bboc_${side} PUBLIC ${BBOC_RESOURCE_DIR})

    _bboc_preprocess_side(bboc_${side} ${BBOC_ENGINE_SOURCES})
    target_compile_definitions(bboc_${side} PUBLIC BBOC_RESOURCE_PATH="${BBOC_RESOURCE_DIR}")

    target_compile_options(bboc_${side} PRIVATE ${BBOC_CXX_FLAGS})

    string(TOUPPER ${side} _side_upper)
    set(_bboc_macro_name BBOC_${_side_upper})
    target_compile_definitions(bboc_${side} PUBLIC ${_bboc_macro_name})

    target_link_libraries(bboc_${side} PUBLIC
                          spdlog asio reflectcpp bson_static zstr
                          Luau.Compiler Luau.VM)
    target_include_directories(bboc_${side} PUBLIC ${ASIO_INCLUDE_DIR} ${SPDLOG_INCLUDE_DIR} ${INCBIN_INCLUDE_DIR} ${BSON_INCLUDE_DIR})
    
    target_compile_definitions(bboc_${side} PUBLIC $<$<CONFIG:DEBUG>:DEBUG>
                                                   $<$<OR:$<CONFIG:DEBUG>,$<BOOL:${BBOC_VERBOSE_LOGS}>>:BBOC_VERBOSE_LOGS>
                                                   "SPDLOG_ACTIVE_LEVEL=$<IF:$<OR:$<CONFIG:DEBUG>,$<BOOL:${BBOC_VERBOSE_LOGS}>>,SPDLOG_LEVEL_TRACE,SPDLOG_LEVEL_INFO>"
                                                   REFLECTCPP_C_ARRAYS_OR_INHERITANCE)

    if ("${side}" STREQUAL "client")
        # Client specific libraries
        target_link_libraries(bboc_${side} PUBLIC sfml-window sfml-graphics sfml-system sfml-audio OpenAL)
        target_include_directories(bboc_${side} PUBLIC ${SFML_INCLUDE_DIR})
    endif()

    if ("${side}" STREQUAL "server")
        # Server specific actions
    endif()

    message(STATUS "Added BBOC ${side} library target")
endfunction()

_bboc_add_side(client)
_bboc_add_side(server)

function(_bboc_add_target_side target side)
    add_executable(${target}_${side} ${ARGN})

    _bboc_preprocess_side(${target}_${side} ${ARGN})

    target_compile_options(${target}_${side} PRIVATE ${BBOC_CXX_FLAGS})
    target_compile_definitions(${target}_${side} PUBLIC BBOC_${side}
                                                        $<$<CONFIG:DEBUG>:DEBUG>)
    target_link_libraries(${target}_${side} bboc_${side})
endfunction()

function(bboc_add_executable target)
    _bboc_add_target_side(${target} client ${ARGN})
    _bboc_add_target_side(${target} server ${ARGN})
endfunction()
