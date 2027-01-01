# =============================================================
# Copyright (c) 2026-2027 PhiARC Inc
# SPDX-License-Identifier: Apache-2.0
# https://gitlab.com/phiarc/ldpc-matrix-generator
# =============================================================
# Path /CMakeLists.txt
# CMakeLists of project.


cmake_minimum_required(VERSION 3.21)

include(cmake/Deps.cmake)

if (NOT SEM_VERSION)
    set(SEM_VERSION "v0.1.0")
endif ()

include(NumericVersion)
get_numeric_version("${SEM_VERSION}" NUMERIC_VERSION)

if (NOT COMPATIBLE_VERSION)
    set(COMPATIBLE_VERSION 0.1.0)
endif ()

project(LdpcMatrixGenerator
    VERSION ${NUMERIC_VERSION}
    LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(PROJECT_DESCRIPTION "A generator and tester for LDPC matrix.")

file(MAKE_DIRECTORY "${PROJECT_BINARY_DIR}/generated")
configure_file(
        cmake/Project.hpp.in
    "${PROJECT_BINARY_DIR}/generated/Project.hpp"
    @ONLY
)

add_subdirectory(src)

include(CTest)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif ()
