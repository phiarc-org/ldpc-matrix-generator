// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /tests/unit/TannerMatrixTest.cpp
// Tests for Tanner Matrix.


#include <gtest/gtest.h>

#include <self/matrix/Matrix.hpp>

TEST(TannerMatrixTest, ConstructionFromSparseMatrix) {
    SparseMatrix sparse(5, 3);
    sparse.adjacency_list.neighbors = {1, 4, 2};
    sparse.adjacency_list.offsets = {0, 2, 3, 3};

    const TannerMatrix kTanner = ToTannerMatrix(sparse);

    EXPECT_EQ(kTanner.width, 5);
    EXPECT_EQ(kTanner.height, 3);

    EXPECT_EQ(kTanner.check_to_variable.neighbors,
              (std::vector<size_t>{1, 4, 2}));
    EXPECT_EQ(kTanner.check_to_variable.offsets,
              (std::vector<size_t>{0, 2, 3, 3}));
    EXPECT_EQ(kTanner.variable_to_check.offsets,
              (std::vector<size_t>{0, 0, 1, 2, 2, 3}));
    EXPECT_EQ(kTanner.variable_to_check.neighbors,
              (std::vector<size_t>{0, 1, 0}));
}

TEST(TannerMatrixTest, HandlesEmptyColumns) {
    SparseMatrix sparse(3, 2);
    sparse.adjacency_list.neighbors = {0, 2};
    sparse.adjacency_list.offsets = {0, 1, 2};

    const TannerMatrix kTanner = ToTannerMatrix(sparse);

    EXPECT_EQ(kTanner.width, 3);
    EXPECT_EQ(kTanner.height, 2);

    EXPECT_EQ(kTanner.check_to_variable.neighbors, (std::vector<size_t>{0, 2}));
    EXPECT_EQ(kTanner.check_to_variable.offsets,
              (std::vector<size_t>{0, 1, 2}));
    EXPECT_EQ(kTanner.variable_to_check.offsets,
              (std::vector<size_t>{0, 1, 1, 2}));
    EXPECT_EQ(kTanner.variable_to_check.neighbors, (std::vector<size_t>{0, 1}));
}

TEST(TannerMatrixTest, HandlesDegreeOneNodes) {
    SparseMatrix sparse(2, 2);
    sparse.adjacency_list.neighbors = {0, 0, 1};
    sparse.adjacency_list.offsets = {0, 1, 3};

    const TannerMatrix kTanner = ToTannerMatrix(sparse);

    EXPECT_EQ(kTanner.width, 2);
    EXPECT_EQ(kTanner.height, 2);
    EXPECT_EQ(kTanner.check_to_variable.neighbors,
              (std::vector<size_t>{0, 0, 1}));
    EXPECT_EQ(kTanner.check_to_variable.offsets,
              (std::vector<size_t>{0, 1, 3}));
    EXPECT_EQ(kTanner.variable_to_check.offsets,
              (std::vector<size_t>{0, 2, 3}));
    EXPECT_EQ(kTanner.variable_to_check.neighbors,
              (std::vector<size_t>{0, 1, 1}));
}

TEST(TannerMatrixTest, HandlesAdjacentEmptyColumns) {
    SparseMatrix sparse(6, 2);
    sparse.adjacency_list.neighbors = {0, 4};
    sparse.adjacency_list.offsets = {0, 1, 2};

    const TannerMatrix kTanner = ToTannerMatrix(sparse);

    EXPECT_EQ(kTanner.width, 6);
    EXPECT_EQ(kTanner.height, 2);
    EXPECT_EQ(kTanner.check_to_variable.neighbors, (std::vector<size_t>{0, 4}));
    EXPECT_EQ(kTanner.check_to_variable.offsets,
              (std::vector<size_t>{0, 1, 2}));
    EXPECT_EQ(kTanner.variable_to_check.offsets,
              (std::vector<size_t>{0, 1, 1, 1, 1, 2, 2}));
    EXPECT_EQ(kTanner.variable_to_check.neighbors, (std::vector<size_t>{0, 1}));
}
