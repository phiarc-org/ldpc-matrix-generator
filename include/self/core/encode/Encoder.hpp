// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/core/encode/Encoder.hpp
// Header for LDPC encoder.


#pragma once

#include <self/matrix/Matrix.hpp>
#include <self/core/encode/EncodeMethod.hpp>

class LdpcEncoder
{
public:
    explicit LdpcEncoder(const SparseMatrix& matrix, const EncodeMethod& method);

    std::vector<uint64_t>& GetCode();
    void Encode();

private:
    const EncodeMethod method_;

    const SparseMatrix& matrix_;
    std::vector<uint64_t> code_;
};
