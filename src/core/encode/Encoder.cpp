// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/core/encode/Encoder.cpp
// LDPC encoder.


#include <self/core/encode/Encoder.hpp>

#include <random>

LdpcEncoder::LdpcEncoder(const SparseMatrix& matrix)
    : matrix_(matrix)
{}

std::vector<uint64_t>& LdpcEncoder::GetCode()
{
    return code_;
}

void LdpcEncoder::Encode()
{
    while (code_.size() < matrix_.width)
        EncodeStep();
}

void LdpcEncoder::EncodeStep()
{
    const size_t kCodeIndex = code_.size();
    const size_t kDataIndex = code_.size() + matrix_.height - matrix_.width;

    code_.push_back(0);

    for (size_t i = matrix_.adjacency_list.offsets[kDataIndex]; i < matrix_.adjacency_list.offsets[kDataIndex + 1]; i++)
        code_[kCodeIndex] ^= code_[matrix_.adjacency_list.neighbors[i]];

}
