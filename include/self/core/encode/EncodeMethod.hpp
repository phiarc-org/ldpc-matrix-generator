// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/core/encode/EncodeMethod.hpp
// Header for encoding method type.


#pragma once

#include <self/core/encode/methods/LowerTriangular.hpp>
#include <self/matrix/Matrix.hpp>
#include <self/method/GenerateMethodType.hpp>

enum class EncodeMethod {
    LowerTriangular,
    Common,
};

namespace encode_method {
inline EncodeMethod Get(const GenerateMethodType& method) {
    if (method == GenerateMethodType::LowerTriangularOnlyRandom)
        return EncodeMethod::LowerTriangular;

    return EncodeMethod::Common;
}

inline void Encode(const EncodeMethod& method, const SparseMatrix& matrix,
                   std::vector<uint64_t>& code) {
    if (method == EncodeMethod::LowerTriangular)
        lower_triangular::Encode(matrix, code);
}
}  // namespace encode_method
