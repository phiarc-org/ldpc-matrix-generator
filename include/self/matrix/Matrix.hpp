// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/matrix/Matrix.hpp
// Header for matrix.


#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include <self/util/AdjacencyList.hpp>

struct OffsetLocation {
    size_t index;
    size_t offset;
};

namespace matrix_util {
size_t GetLocation(size_t width, size_t row, size_t column);
OffsetLocation GetOffset(size_t location);
OffsetLocation GetOffset(size_t width, size_t row, size_t column);
}  // namespace matrix_util

struct DenseMatrix {
    std::vector<uint64_t> data;
    size_t width;
    size_t height;

    DenseMatrix(size_t width, size_t height);

    [[nodiscard]] bool Get(size_t location) const;
    [[nodiscard]] bool Get(size_t row, size_t column) const;
    void Set(size_t location);
    void Set(size_t row, size_t column);
};

struct SparseMatrix {
    AdjacencyList adjacency_list;
    size_t width;
    size_t height;

    SparseMatrix(size_t width, size_t height);
};

struct TannerMatrix {
    AdjacencyList variable_to_check;
    AdjacencyList check_to_variable;

    size_t width;
    size_t height;

    TannerMatrix(size_t width, size_t height);
};

DenseMatrix ToDenseMatrix(const SparseMatrix& matrix);
TannerMatrix ToTannerMatrix(const SparseMatrix& matrix);

#include <self/matrix/Formatter.tpp>
