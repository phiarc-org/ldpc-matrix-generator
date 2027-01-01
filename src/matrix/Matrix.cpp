// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /src/matrix/Matrix.cpp
// Matrix.


#include <self/matrix/Matrix.hpp>

namespace matrix_util {
size_t GetLocation(const size_t width, const size_t row, const size_t column) {
    return row * width + column;
}

OffsetLocation GetOffset(const size_t location) {
    return OffsetLocation{.index = location >> 6, .offset = location & 63};
}

OffsetLocation GetOffset(const size_t width, const size_t row,
                         const size_t column) {
    const size_t kLocation = GetLocation(width, row, column);
    return OffsetLocation{.index = kLocation >> 6, .offset = kLocation & 63};
}

}  // namespace matrix_util

DenseMatrix::DenseMatrix(const size_t width, const size_t height)
    : width(width), height(height) {
    auto [index, offset] = matrix_util::GetOffset(width, height, 0);

    data = std::vector<uint64_t>(index + 1);
}

bool DenseMatrix::Get(const size_t location) const {
    auto [index, offset] = matrix_util::GetOffset(location);

    return (data[index] >> offset) & uint64_t{1};
}

bool DenseMatrix::Get(const size_t row, const size_t column) const {
    auto [index, offset] = matrix_util::GetOffset(width, row, column);

    return (data[index] >> offset) & uint64_t{1};
}

void DenseMatrix::Set(const size_t location) {
    auto [index, offset] = matrix_util::GetOffset(location);

    data[index] = data[index] | (uint64_t{1} << offset);
}

void DenseMatrix::Set(const size_t row, const size_t column) {
    auto [index, offset] = matrix_util::GetOffset(width, row, column);

    data[index] = data[index] | (uint64_t{1} << offset);
}

SparseMatrix::SparseMatrix(const size_t width, const size_t height)
    : width(width), height(height) {}

TannerMatrix::TannerMatrix(const size_t width, const size_t height)
    : width(width), height(height) {}

DenseMatrix ToDenseMatrix(const SparseMatrix& matrix) {
    DenseMatrix result(matrix.width, matrix.height);
    for (size_t row = 0; row < matrix.height; ++row)
        for (size_t index = matrix.adjacency_list.offsets[row];
             index < matrix.adjacency_list.offsets[row + 1]; ++index)
            result.Set(row, matrix.adjacency_list.neighbors[index]);
    return result;
}

TannerMatrix ToTannerMatrix(const SparseMatrix& matrix) {
    TannerMatrix result(matrix.width, matrix.height);

    result.check_to_variable.offsets.resize(matrix.height + 1);
    result.variable_to_check.offsets.resize(matrix.width + 1);

    std::vector<size_t> vn_number(matrix.width);

    for (size_t cn = 0; cn < matrix.height; cn++)
        for (size_t index = matrix.adjacency_list.offsets[cn];
             index < matrix.adjacency_list.offsets[cn + 1]; index++) {
            const size_t kVariableLocation =
                matrix.adjacency_list.neighbors[index];
            vn_number[kVariableLocation]++;
        }

    result.variable_to_check.offsets[0] = 0;
    for (size_t i = 0; i < result.variable_to_check.offsets.size() - 1; i++) {
        result.variable_to_check.offsets[i + 1] =
            vn_number[i] + result.variable_to_check.offsets[i];
        vn_number[i] = result.variable_to_check.offsets[i];
    }

    result.check_to_variable.neighbors.reserve(
        matrix.adjacency_list.neighbors.size());
    result.variable_to_check.neighbors.resize(
        matrix.adjacency_list.neighbors.size());

    for (size_t cn = 0; cn < matrix.height; cn++) {
        for (size_t index = matrix.adjacency_list.offsets[cn];
             index < matrix.adjacency_list.offsets[cn + 1]; index++) {
            const size_t kVariableLocation =
                matrix.adjacency_list.neighbors[index];
            result.check_to_variable.neighbors.push_back(kVariableLocation);
            result.variable_to_check.neighbors[vn_number[kVariableLocation]++] =
                cn;
        }
        result.check_to_variable.offsets[cn + 1] =
            result.check_to_variable.neighbors.size();
    }

    return result;
}
