// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/core/Decoder.hpp
// Header for LDPC decoder.


#pragma once

#include <self/generate/Matrix.hpp>

class LdpcDecoder
{
public:
    explicit LdpcDecoder(const SparseMatrix& matrix, double sigma, double alpha);

    [[nodiscard]] std::vector<bool> GetCode() const;
    void Load(std::vector<double>& signal);

    bool Decode(size_t max);

    void DecodeStep();
    [[nodiscard]] bool Check() const;

private:
    const TannerMatrix decoder_matrix_;
    const SparseMatrix& encoder_matrix_;

    const double frac_sigma_2_;
    const double alpha_;

    std::vector<double>* posterior_llr_{};

    std::vector<double> channel_llr_;
    std::vector<double> check_to_variable_messages_;

};
