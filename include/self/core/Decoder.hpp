// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/core/Decoder.hpp
// Header for LDPC decoder.


#pragma once

#include <self/matrix/Matrix.hpp>

class LdpcDecoder {
   public:
    explicit LdpcDecoder(const SparseMatrix& matrix, double sigma,
                         double alpha);

    [[nodiscard]] std::vector<bool> GetDecodedBits() const;
    void LoadSignal(std::vector<double>& received_signal);

    bool Decode(size_t max_iterations);

    void RunNmsIteration();
    [[nodiscard]] bool SatisfiesParityChecks() const;

   private:
    const TannerMatrix tanner_matrix_;
    const SparseMatrix& encoder_matrix_;

    const double llr_scale_;
    const double nms_scale_;

    std::vector<double>* posterior_llr_{};

    std::vector<double> channel_llr_;
    std::vector<double> check_to_variable_messages_;
};
