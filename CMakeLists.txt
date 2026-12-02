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

cmake_minimum_required(VERSION 4.3)

set(AZOTH_BASE_BUILD_VERSION 1.0.0)

project(AzothBase
        VERSION ${AZOTH_BASE_BUILD_VERSION}
        DESCRIPTION "Platform detection, compiler attributes and preprocessor helpers shared by the Azoth libraries"
        HOMEPAGE_URL "https://github.com/AzothEngine/azoth-base"
        LANGUAGES CXX
)

set(AZOTH_BASE_IS_TOP_LEVEL ${PROJECT_IS_TOP_LEVEL})

option(AZOTH_BASE_BUILD_TESTS "Build the test suite" ${AZOTH_BASE_IS_TOP_LEVEL})
option(AZOTH_BASE_INSTALL "Generate the install and export rules" ${AZOTH_BASE_IS_TOP_LEVEL})
option(AZOTH_BASE_ENABLE_CLANG_TIDY "Run clang-tidy over the headers while building the tests" OFF)
option(AZOTH_CONFIG_DISABLE_FORCE_INLINE "Make AZO_FORCE_INLINE plain inline" OFF)
option(AZOTH_CONFIG_DISABLE_NOEXCEPT "Disable exception specifications in AZO_NOEXCEPT macros" OFF)

include(GNUInstallDirs)
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(AzothAppleLink)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/lib/include")
    set(AZOTH_BASE_SOURCE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")
elseif(AZOTH_LIBRARY_TREE)
    set(AZOTH_BASE_SOURCE_ROOT "${AZOTH_LIBRARY_TREE}")
else()
    message(FATAL_ERROR "AzothBase: ${CMAKE_CURRENT_SOURCE_DIR}/lib/include missing. Set AZOTH_LIBRARY_TREE and AZOTH_LIBRARY_LICENSES_DIR.")
endif()

include(cmake/Sources.cmake)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../../cmake/__harness/InTree.cmake")
    include("${CMAKE_CURRENT_SOURCE_DIR}/../../cmake/__harness/InTree.cmake")
    azoth_package_sources(base)
else()
    include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/AzothPublicSources.cmake")
    azoth_public_sources(base)
endif()
list(TRANSFORM AZOTH_BASE_HEADERS PREPEND "${CMAKE_INSTALL_INCLUDEDIR}/" OUTPUT_VARIABLE _installed_headers)
list(TRANSFORM AZOTH_BASE_HEADERS PREPEND "${AZOTH_BASE_SOURCE_ROOT}/lib/include/")

add_library(AzothBase INTERFACE)
add_library(azoth::base ALIAS AzothBase)
set_target_properties(AzothBase PROPERTIES EXPORT_NAME base)
target_compile_features(AzothBase INTERFACE cxx_std_23)
# Every consumer can read a C feature only when the top directory enables C. A nested package's C is not enough.
get_directory_property(_top_has_c DIRECTORY "${CMAKE_SOURCE_DIR}" DEFINITION CMAKE_C_COMPILER_LOADED)
if(_top_has_c)
    target_compile_features(AzothBase INTERFACE c_std_17)
endif()
target_sources(AzothBase PUBLIC "$<BUILD_INTERFACE:${AZOTH_BASE_HEADERS}>")
target_sources(AzothBase INTERFACE "$<INSTALL_INTERFACE:${_installed_headers}>")
target_compile_definitions(AzothBase INTERFACE
        AZOTH_CONFIG_DISABLE_FORCE_INLINE=$<BOOL:${AZOTH_CONFIG_DISABLE_FORCE_INLINE}>
        AZOTH_CONFIG_DISABLE_NOEXCEPT=$<BOOL:${AZOTH_CONFIG_DISABLE_NOEXCEPT}>
)

# MSVC stable_sort buffers in std::aligned_storage. Without this it refuses elements aligned above max_align_t.
if(MSVC)
    target_compile_definitions(AzothBase INTERFACE _ENABLE_EXTENDED_ALIGNED_STORAGE)
endif()

if(WIN32)
    target_compile_definitions(AzothBase INTERFACE NOMINMAX)
endif()

if(AZOTH_BASE_SOURCE_ROOT STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    target_include_directories(AzothBase INTERFACE
            $<BUILD_INTERFACE:${AZOTH_BASE_SOURCE_ROOT}/lib/include>
            $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    )
    target_sources(AzothBase INTERFACE
            FILE_SET HEADERS
            BASE_DIRS ${AZOTH_BASE_SOURCE_ROOT}/lib/include
            FILES ${AZOTH_BASE_HEADERS}
    )
else()
    set(_tree "${CMAKE_CURRENT_BINARY_DIR}/include")
    foreach(_header IN LISTS AZOTH_BASE_HEADERS)
        file(RELATIVE_PATH _relative "${AZOTH_BASE_SOURCE_ROOT}/lib/include" "${_header}")

        # include-cleaner reads always_keep from the included forwarder.
        file(READ "${_header}" _text)
        string(FIND "${_text}" "IWYU pragma: always_keep" _keep)
        set(_pragma "")
        if(NOT _keep EQUAL -1)
            set(_pragma "// IWYU pragma: always_keep\n")
        endif()
        file(CONFIGURE OUTPUT "${_tree}/${_relative}" CONTENT "#pragma once\n${_pragma}#include \"${_header}\" // IWYU pragma: export\n")
        if(AZOTH_BASE_INSTALL)
            get_filename_component(_directory "${_relative}" DIRECTORY)
            install(FILES "${_header}" DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/${_directory}")
        endif()
    endforeach()
    target_include_directories(AzothBase INTERFACE
            $<BUILD_INTERFACE:${_tree}>
            $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    )
endif()

# config/platform.hpp refuses x86-64 without the AVX2 FMA F16C BMI1 and BMI2 floor.
if(APPLE AND CMAKE_OSX_ARCHITECTURES)
    set(AZOTH_BASE_TARGET_ARCHS ${CMAKE_OSX_ARCHITECTURES})
elseif(CMAKE_CXX_COMPILER_ARCHITECTURE_ID)
    set(AZOTH_BASE_TARGET_ARCHS ${CMAKE_CXX_COMPILER_ARCHITECTURE_ID})
else()
    set(AZOTH_BASE_TARGET_ARCHS ${CMAKE_SYSTEM_PROCESSOR})
endif()
list(LENGTH AZOTH_BASE_TARGET_ARCHS _arch_count)
foreach(_arch IN LISTS AZOTH_BASE_TARGET_ARCHS)
    if(NOT _arch MATCHES "^(x86_64|AMD64|amd64|x64)$")
        continue()
    endif()

    if(MSVC)
        target_compile_options(AzothBase INTERFACE /arch:AVX2)
    elseif(_arch_count GREATER 1)
        target_compile_options(AzothBase INTERFACE
                "SHELL:-Xarch_${_arch} -mavx2" "SHELL:-Xarch_${_arch} -mfma" "SHELL:-Xarch_${_arch} -mf16c"
                "SHELL:-Xarch_${_arch} -mbmi" "SHELL:-Xarch_${_arch} -mbmi2")
    else()
        target_compile_options(AzothBase INTERFACE -mavx2 -mfma -mf16c -mbmi -mbmi2)
    endif()
endforeach()

if(AZOTH_BASE_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(AZOTH_BASE_INSTALL)
    include(CMakePackageConfigHelpers)

    install(TARGETS AzothBase
            EXPORT AzothBaseTargets
            FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    )

    install(EXPORT AzothBaseTargets
            FILE AzothBaseTargets.cmake
            NAMESPACE azoth::
            DESTINATION ${CMAKE_INSTALL_DATADIR}/cmake/AzothBase
    )

    configure_package_config_file(
            cmake/AzothBaseConfig.cmake.in
            "${CMAKE_CURRENT_BINARY_DIR}/AzothBaseConfig.cmake"
            INSTALL_DESTINATION ${CMAKE_INSTALL_DATADIR}/cmake/AzothBase
    )

    write_basic_package_version_file(
            "${CMAKE_CURRENT_BINARY_DIR}/AzothBaseConfigVersion.cmake"
            VERSION ${PROJECT_VERSION}
            COMPATIBILITY SameMinorVersion
            ARCH_INDEPENDENT
    )

    install(FILES
            "${CMAKE_CURRENT_BINARY_DIR}/AzothBaseConfig.cmake"
            "${CMAKE_CURRENT_BINARY_DIR}/AzothBaseConfigVersion.cmake"
            DESTINATION ${CMAKE_INSTALL_DATADIR}/cmake/AzothBase
    )

    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
        set(_license "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
    else()
        set(_license "${AZOTH_LIBRARY_LICENSES_DIR}/LicenseRef-Azoth-Public-1.0.txt")
    endif()
    install(FILES "${_license}"
            DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/licenses/AzothBase
            RENAME LICENSE
    )
endif()
