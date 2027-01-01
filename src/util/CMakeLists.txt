# =============================================================
# Copyright (c) 2026-2027 PhiARC Inc
# SPDX-License-Identifier: Apache-2.0
# https://gitlab.com/phiarc/ldpc-matrix-generator
# =============================================================
# Path /util/CMakeLists.txt
# CMakeLists of tools module.


add_library(LdpcMatrixGenerator_Util INTERFACE)
add_library(LdpcMatrixGenerator::Util ALIAS LdpcMatrixGenerator_Util)

target_include_directories(LdpcMatrixGenerator_Util
    INTERFACE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/generated>
)
