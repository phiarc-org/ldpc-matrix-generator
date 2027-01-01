// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /tests/unit/SparseMatrixTest.cpp
// Tests for SparseMatrix.


#include <gtest/gtest.h>

#include <self/matrix/Matrix.hpp>

TEST(SparseMatrixTest, Construction) {
    const SparseMatrix kMatrix(65, 2);

    EXPECT_EQ(kMatrix.width, 65);
    EXPECT_EQ(kMatrix.height, 2);
    EXPECT_TRUE(kMatrix.adjacency_list.offsets.empty());
    EXPECT_TRUE(kMatrix.adjacency_list.neighbors.empty());
}
