// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/core/encode/methods/LowerTriangular.cpp
// Lower-triangular encoding method.


#include <self/core/encode/methods/LowerTriangular.hpp>

namespace lower_triangular
{
    void Encode(const SparseMatrix& matrix, std::vector<uint64_t>& code)
    {
        while (code.size() < matrix.width)
            EncodeStep(matrix, code);
    }

    void EncodeStep(const SparseMatrix& matrix, std::vector<uint64_t>& code)
    {
        const size_t kCodeIndex = code.size();
        const size_t kDataIndex = code.size() + matrix.height - matrix.width;

        code.push_back(0);

        for (size_t i = matrix.adjacency_list.offsets[kDataIndex]; i < matrix.adjacency_list.offsets[kDataIndex + 1]; i++)
            code[kCodeIndex] ^= code[matrix.adjacency_list.neighbors[i]];
    }
}
