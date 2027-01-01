# =============================================================
# Copyright (c) 2026-2027 PhiARC Inc
# SPDX-License-Identifier: Apache-2.0
# https://gitlab.com/phiarc/ldpc-matrix-generator
# =============================================================
# Path /tests/CMakeLists.txt
# CMakeLists of Tests.

enable_testing()


FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.18.0
        GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(googletest)


add_executable(LdpcMatrixGenerator_Test
        unit/DenseMatrixTest.cpp
        unit/SparseMatrixTest.cpp
        unit/TannerMatrixTest.cpp
        unit/DecoderTest.cpp
)

target_link_libraries(LdpcMatrixGenerator_Test
        PRIVATE
        GTest::gtest_main
        LdpcMatrixGenerator_Core
        LdpcMatrixGenerator_Matrix
)

include(GoogleTest)

gtest_discover_tests(LdpcMatrixGenerator_Test)
