# =============================================================
# Copyright (c) 2026-2027 PhiARC Inc
# SPDX-License-Identifier: Apache-2.0
# https://gitlab.com/phiarc/ldpc-matrix-generator
# =============================================================
# Path /core/encode/CMakeLists.txt
# CMakeLists of encode methods module.

add_library(LdpcMatrixGenerator_Core_Encode Encoder.cpp methods/LowerTriangular.cpp)
add_library(LdpcMatrixGenerator::Core::Encode ALIAS LdpcMatrixGenerator_Core_Encode)

target_include_directories(LdpcMatrixGenerator_Core_Encode
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/generated>
)

target_link_libraries(LdpcMatrixGenerator_Core_Encode
    PRIVATE
        spdlog::spdlog_header_only
        LdpcMatrixGenerator::Matrix
        LdpcMatrixGenerator::Util
)
