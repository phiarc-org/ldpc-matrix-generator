// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/core/encode/Encoder.hpp
// Header for LDPC encoder.


#pragma once

#include <self/core/encode/EncodeMethod.hpp>
#include <self/matrix/Matrix.hpp>

class LdpcEncoder {
   public:
    explicit LdpcEncoder(const SparseMatrix& matrix,
                         const EncodeMethod& method);

    std::vector<uint64_t>& GetCode();
    void Encode();

   private:
    const EncodeMethod method_;

    const SparseMatrix& matrix_;
    std::vector<uint64_t> code_;
};
