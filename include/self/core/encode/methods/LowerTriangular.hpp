// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/core/encode/methods/LowerTriangular.hpp
// Header for lower-triangular encoding method.


#pragma once

#include <self/matrix/Matrix.hpp>

namespace lower_triangular {
void Encode(const SparseMatrix& matrix, std::vector<uint64_t>& code);
void EncodeStep(const SparseMatrix& matrix, std::vector<uint64_t>& code);
}  // namespace lower_triangular
