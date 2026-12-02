# Copyright (c) 2026 Ian Pike.
# SPDX-License-Identifier: LicenseRef-Azoth-Public-1.0 OR LicenseRef-Azoth-Commercial
#
# Licensed under the Azoth Public License, Version 1.0 (the "License"). You may
# not use this file except in compliance with the License. You may obtain a copy
# of the License in LICENSES/LicenseRef-Azoth-Public-1.0.txt or in a LICENSE
# file at the root of the repository or package that contains this file.
#
# Unless a Commercial License covers it, copying, modifying, distributing,
# deploying, installing, or running this file, or Training an AI System on it,
# with notice of the License accepts the License as its Section 8 provides. The
# License allows noncommercial use only, requires everything built from this
# file, including trained models and their weights, to be shared under the
# License with its source, and forbids Military Use and License Washing. Text
# and data mining of this file is reserved under Section 11.5 of the License.
#
# This file is provided "AS IS", WITHOUT WARRANTY OF ANY KIND. See the License
# for the terms governing it.
#
# Commercial licensing: ianpike98cs@gmail.com.

enable_language(C)

set(CMAKE_CXX_EXTENSIONS OFF)

# Headers have no translation units. Tidy runs over the tests and one of them includes each header.
if(AZOTH_BASE_ENABLE_CLANG_TIDY)
    set(_tidy_names clang-tidy)
    if(DEFINED ENV{CLANG_TIDY} AND NOT "$ENV{CLANG_TIDY}" STREQUAL "")
        set(_tidy_names "$ENV{CLANG_TIDY}")
    endif()
    find_program(AZOTH_BASE_CLANG_TIDY_EXE
            NAMES ${_tidy_names}
            PATHS /opt/homebrew/opt/llvm/bin /usr/local/opt/llvm/bin
            DOC "Path to clang-tidy"
            NO_CACHE
    )
    if(NOT AZOTH_BASE_CLANG_TIDY_EXE)
        message(FATAL_ERROR "AZOTH_BASE_ENABLE_CLANG_TIDY=ON: clang-tidy not found")
    endif()

    # The per-header sources are in the build tree where clang-tidy finds no .clang-tidy.
    set(_tidy_args "--config-file=${PROJECT_SOURCE_DIR}/.clang-tidy" "--header-filter=${AZOTH_BASE_SOURCE_ROOT}/lib/include/azoth/base/")
    if(APPLE)
        set(_sdk_path "${CMAKE_OSX_SYSROOT}")
        if(NOT _sdk_path)
            execute_process(COMMAND xcrun --show-sdk-path OUTPUT_VARIABLE _sdk_path OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
        endif()

        if(_sdk_path)
            list(APPEND _tidy_args "--extra-arg=-isysroot" "--extra-arg=${_sdk_path}")
        endif()
    endif()
    set(CMAKE_CXX_CLANG_TIDY "${AZOTH_BASE_CLANG_TIDY_EXE}" ${_tidy_args})
    message(STATUS "AzothBase tests: clang-tidy ${AZOTH_BASE_CLANG_TIDY_EXE}")
endif()

set(_include_root "${AZOTH_BASE_SOURCE_ROOT}/lib/include")
set(_generated "${CMAKE_CURRENT_BINARY_DIR}/self_contained")

set(_self_contained_sources)
foreach(_header IN LISTS AZOTH_BASE_HEADERS)
    file(RELATIVE_PATH _rel "${_include_root}" "${_header}")
    if(_rel MATCHES "^azoth/base/config/__compilers/")
        continue()
    endif()

    string(MAKE_C_IDENTIFIER "${_rel}" _id)
    set(_source "${_generated}/${_id}.cpp")
    file(CONFIGURE OUTPUT "${_source}" CONTENT "#include \"${_rel}\"\n#include \"${_rel}\"\n" @ONLY)
    list(APPEND _self_contained_sources "${_source}")
endforeach()

add_library(azoth_base_self_contained OBJECT ${_self_contained_sources})
if(AZOTH_BASE_ENABLE_CLANG_TIDY)
    # Each source includes its header twice and uses nothing from it.
    set_target_properties(azoth_base_self_contained PROPERTIES
            CXX_CLANG_TIDY "${CMAKE_CXX_CLANG_TIDY};--checks=-misc-include-cleaner,-readability-duplicate-include")
endif()
target_link_libraries(azoth_base_self_contained PRIVATE azoth::base)

add_executable(azoth_base_tests base_tests.cpp)
target_link_libraries(azoth_base_tests PRIVATE azoth::base)
add_test(NAME azoth_base_tests COMMAND azoth_base_tests)

foreach(_std 17 23)
    foreach(_order header_first standard_headers_first)
        set(_target azoth_base_c${_std})
        if(_order STREQUAL standard_headers_first)
            string(APPEND _target _standard_headers_first)
        endif()
        add_executable(${_target} c23_compat.c)
        target_link_libraries(${_target} PRIVATE azoth::base)
        set_target_properties(${_target} PROPERTIES C_STANDARD ${_std} C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
        if(_order STREQUAL standard_headers_first)
            target_compile_definitions(${_target} PRIVATE AZOTH_TEST_STANDARD_HEADERS_FIRST)
        endif()
        add_test(NAME ${_target} COMMAND ${_target})
    endforeach()
endforeach()

set(_attribute_standards 17)
if("c_std_23" IN_LIST CMAKE_C_COMPILE_FEATURES)
    list(APPEND _attribute_standards 23)
endif()

foreach(_std IN LISTS _attribute_standards)
    foreach(_mode native portable)
        set(_target azoth_base_attributes_c${_std}_${_mode})
        add_executable(${_target} attributes.c)
        target_link_libraries(${_target} PRIVATE azoth::base)
        set_target_properties(${_target} PROPERTIES C_STANDARD ${_std} C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
        if(_mode STREQUAL portable)
            target_compile_definitions(${_target} PRIVATE AZOTH_CONFIG_NO_EXTENSIONS)
        endif()

        if(MSVC)
            target_compile_options(${_target} PRIVATE /W4 /WX)
        else()
            target_compile_options(${_target} PRIVATE -Wall -Wextra -Werror -pedantic-errors)
            if(_mode STREQUAL portable AND CMAKE_C_COMPILER_ID STREQUAL "GNU")
                target_compile_options(${_target} PRIVATE -Wno-implicit-fallthrough)
            endif()
        endif()
        add_test(NAME ${_target} COMMAND ${_target})
    endforeach()
endforeach()

add_executable(azoth_base_attributes_cpp attributes.cpp)
target_link_libraries(azoth_base_attributes_cpp PRIVATE azoth::base)
if(MSVC)
    target_compile_options(azoth_base_attributes_cpp PRIVATE /W4 /WX)
else()
    target_compile_options(azoth_base_attributes_cpp PRIVATE -Wall -Wextra -Werror -pedantic-errors)
endif()
add_test(NAME azoth_base_attributes_cpp COMMAND azoth_base_attributes_cpp)

set(_c_self_contained_sources)
foreach(_header IN LISTS AZOTH_BASE_HEADERS)
    file(RELATIVE_PATH _rel "${_include_root}" "${_header}")
    if(_rel MATCHES "^azoth/base/config/__compilers/")
        continue()
    endif()

    string(MAKE_C_IDENTIFIER "${_rel}" _id)
    set(_source "${_generated}/${_id}.c")
    file(CONFIGURE OUTPUT "${_source}" CONTENT "#include \"${_rel}\"\n#include \"${_rel}\"\nint ${_id};\n" @ONLY)
    list(APPEND _c_self_contained_sources "${_source}")
endforeach()

foreach(_std IN LISTS _attribute_standards)
    set(_target azoth_base_c${_std}_self_contained)
    add_library(${_target} OBJECT ${_c_self_contained_sources})
    target_link_libraries(${_target} PRIVATE azoth::base)
    set_target_properties(${_target} PROPERTIES C_STANDARD ${_std} C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
    if(MSVC)
        target_compile_options(${_target} PRIVATE /W4 /WX)
    else()
        target_compile_options(${_target} PRIVATE -Wall -Wextra -Werror -pedantic-errors)
    endif()
    set(_target azoth_base_c${_std}_tests)
    add_executable(${_target} base_tests.c)
    target_link_libraries(${_target} PRIVATE azoth::base)
    set_target_properties(${_target} PROPERTIES C_STANDARD ${_std} C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
    if(MSVC)
        target_compile_options(${_target} PRIVATE /W4 /WX)
    else()
        target_compile_options(${_target} PRIVATE -Wall -Wextra -Werror -pedantic-errors)
    endif()
    add_test(NAME ${_target} COMMAND ${_target})
endforeach()
