// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/core/encode/Encoder.hpp
// Header for LDPC encoder.


#pragma once

#include <self/matrix/Matrix.hpp>

class LdpcEncoder
{
public:
    explicit LdpcEncoder(const SparseMatrix& matrix);

    std::vector<uint64_t>& GetCode();
    void Encode();

    void EncodeStep();

private:
    const SparseMatrix& matrix_;
    std::vector<uint64_t> code_;
};
