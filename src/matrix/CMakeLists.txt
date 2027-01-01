# =============================================================
# Copyright (c) 2026-2027 PhiARC Inc
# SPDX-License-Identifier: Apache-2.0
# https://gitlab.com/phiarc/ldpc-matrix-generator
# =============================================================
# Path /matrix/CMakeLists.txt
# CMakeLists of matrix module.


add_library(LdpcMatrixGenerator_Matrix Matrix.cpp)
add_library(LdpcMatrixGenerator::Matrix ALIAS LdpcMatrixGenerator_Matrix)

target_include_directories(LdpcMatrixGenerator_Matrix
        PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/generated>
)

target_link_libraries(LdpcMatrixGenerator_Matrix
    PRIVATE
        spdlog::spdlog_header_only
        LdpcMatrixGenerator::Util
)
