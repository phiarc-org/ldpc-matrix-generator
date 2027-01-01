# =============================================================
# Copyright (c) 2026-2027 PhiARC Inc
# SPDX-License-Identifier: Apache-2.0
# https://gitlab.com/phiarc/ldpc-matrix-generator
# =============================================================
# Path /common/CMakeLists.txt
# CMakeLists of common class module.


add_library(LdpcMatrixGenerator_Common Config.cpp)
add_library(LdpcMatrixGenerator::Common ALIAS LdpcMatrixGenerator_Common)

target_include_directories(LdpcMatrixGenerator_Common
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/generated>
)

target_link_libraries(LdpcMatrixGenerator_Common
    PUBLIC
        spdlog::spdlog_header_only
    PRIVATE
        tomlplusplus::tomlplusplus
        LdpcMatrixGenerator::Method
)
