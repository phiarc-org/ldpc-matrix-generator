// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/core/encode/Encoder.cpp
// LDPC encoder.


#include <self/core/encode/Encoder.hpp>

#include <random>

LdpcEncoder::LdpcEncoder(const SparseMatrix& matrix, const EncodeMethod& method)
    : method_(method)
    , matrix_(matrix)
{}

std::vector<uint64_t>& LdpcEncoder::GetCode()
{
    return code_;
}

void LdpcEncoder::Encode()
{
    encode_method::Encode(method_, matrix_, code_);
}
