// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /test/unit/DenseMatrixTest.cpp
// Tests for DenseMatrix.


#include <gtest/gtest.h>

#include <self/matrix/Matrix.hpp>

TEST(DenseMatrixTest, CreatesZeroInitializedMatrix)
{
    const DenseMatrix kMatrix(65, 2);

    EXPECT_EQ(kMatrix.width, 65);
    EXPECT_EQ(kMatrix.height, 2);
    EXPECT_FALSE(kMatrix.Get(0, 0));
    EXPECT_FALSE(kMatrix.Get(0, 64));
    EXPECT_FALSE(kMatrix.Get(1, 0));
    EXPECT_FALSE(kMatrix.Get(1, 64));
}

TEST(DenseMatrixTest, GetsAndSetsByCoordinatesAndLocation)
{
    DenseMatrix matrix(65, 2);

    matrix.Set(0, 64);
    matrix.Set(65);

    EXPECT_TRUE(matrix.Get(0, 64));
    EXPECT_TRUE(matrix.Get(65));
    EXPECT_FALSE(matrix.Get(0, 63));
    EXPECT_FALSE(matrix.Get(1, 1));
}
