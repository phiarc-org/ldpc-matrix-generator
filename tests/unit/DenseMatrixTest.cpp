// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /tests/unit/DenseMatrixTest.cpp
// Tests for DenseMatrix.


#include <gtest/gtest.h>

#include <self/matrix/Matrix.hpp>

TEST(DenseMatrixTest, CreatesZeroInitializedMatrix) {
    const DenseMatrix kMatrix(65, 2);

    EXPECT_EQ(kMatrix.width, 65);
    EXPECT_EQ(kMatrix.height, 2);
    EXPECT_FALSE(kMatrix.Get(0, 0));
    EXPECT_FALSE(kMatrix.Get(0, 64));
    EXPECT_FALSE(kMatrix.Get(1, 0));
    EXPECT_FALSE(kMatrix.Get(1, 64));
}

TEST(DenseMatrixTest, GetsAndSetsByCoordinatesAndLocation) {
    DenseMatrix matrix(65, 2);

    matrix.Set(0, 64);
    matrix.Set(65);

    EXPECT_TRUE(matrix.Get(0, 64));
    EXPECT_TRUE(matrix.Get(65));
    EXPECT_FALSE(matrix.Get(0, 63));
    EXPECT_FALSE(matrix.Get(1, 1));
}

TEST(DenseMatrixTest, ConstructionFromSparseMatrix) {
    {
        SparseMatrix sparse(5, 3);
        sparse.adjacency_list.neighbors = {1, 4, 2};
        sparse.adjacency_list.offsets = {0, 2, 3, 3};

        const DenseMatrix kDenseMatrix = ToDenseMatrix(sparse);

        EXPECT_EQ(kDenseMatrix.width, 5);
        EXPECT_EQ(kDenseMatrix.height, 3);

        EXPECT_TRUE(kDenseMatrix.Get(0, 1));
        EXPECT_TRUE(kDenseMatrix.Get(0, 4));
        EXPECT_TRUE(kDenseMatrix.Get(1, 2));

        EXPECT_FALSE(kDenseMatrix.Get(0, 0));
        EXPECT_FALSE(kDenseMatrix.Get(1, 1));
        EXPECT_FALSE(kDenseMatrix.Get(2, 0));
    }

    {
        SparseMatrix sparse(7, 5);
        sparse.adjacency_list.neighbors = {1, 4, 2, 3, 6, 3, 4, 6, 3};
        sparse.adjacency_list.offsets = {0, 2, 5, 6, 8, 9};

        const DenseMatrix kDenseMatrix = ToDenseMatrix(sparse);

        EXPECT_EQ(kDenseMatrix.width, 7);
        EXPECT_EQ(kDenseMatrix.height, 5);

        EXPECT_TRUE(kDenseMatrix.Get(0, 1));
        EXPECT_TRUE(kDenseMatrix.Get(0, 4));
        EXPECT_TRUE(kDenseMatrix.Get(1, 2));
        EXPECT_TRUE(kDenseMatrix.Get(1, 3));
        EXPECT_TRUE(kDenseMatrix.Get(2, 3));
        EXPECT_TRUE(kDenseMatrix.Get(3, 4));
        EXPECT_TRUE(kDenseMatrix.Get(3, 6));
        EXPECT_TRUE(kDenseMatrix.Get(4, 3));

        EXPECT_FALSE(kDenseMatrix.Get(0, 2));
        EXPECT_FALSE(kDenseMatrix.Get(3, 3));
        EXPECT_FALSE(kDenseMatrix.Get(4, 4));
    }
}
