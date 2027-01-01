// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /src/core/Decoder.cpp
// LDPC decoder.


#include <self/core/Decoder.hpp>

#include <algorithm>

static constexpr double kDoubleMax = std::numeric_limits<double>::max() / 2;

LdpcDecoder::LdpcDecoder(const SparseMatrix& matrix, const double sigma,
                         const double alpha)
    : tanner_matrix_(ToTannerMatrix(matrix)),
      encoder_matrix_(matrix),
      llr_scale_(1 / (sigma * sigma)),
      nms_scale_(alpha),
      check_to_variable_messages_(matrix.adjacency_list.neighbors.size()) {}

std::vector<bool> LdpcDecoder::GetDecodedBits() const {
    std::vector<bool> code;
    code.reserve(posterior_llr_->size());

    for (const double& kLlr : *posterior_llr_) code.push_back(kLlr < 0);

    return code;
}

void LdpcDecoder::LoadSignal(std::vector<double>& received_signal) {
    posterior_llr_ = &received_signal;
    channel_llr_.resize(received_signal.size());
    for (size_t variable = 0; variable < received_signal.size(); variable++)
        channel_llr_[variable] = 2 * received_signal[variable] * llr_scale_;
    received_signal = channel_llr_;
}

bool LdpcDecoder::Decode(const size_t max_iterations) {
    std::ranges::fill(check_to_variable_messages_, 0);
    *posterior_llr_ = channel_llr_;
    size_t count = 0;
    while (count++ < max_iterations) {
        if (SatisfiesParityChecks()) return true;
        RunNmsIteration();
    }
    return SatisfiesParityChecks();
}

void LdpcDecoder::RunNmsIteration() {
    for (size_t cn = 0; cn < tanner_matrix_.height; cn++) {
        bool total_sign = false;
        double smallest_first = kDoubleMax;
        double smallest_second = kDoubleMax;
        size_t smallest_first_edge = std::numeric_limits<size_t>::max();
        for (size_t edge = tanner_matrix_.check_to_variable.offsets[cn];
             edge < tanner_matrix_.check_to_variable.offsets[cn + 1]; edge++) {
            const size_t kVariable =
                tanner_matrix_.check_to_variable.neighbors[edge];
            const double kExtrinsic = (*posterior_llr_)[kVariable] -
                                      check_to_variable_messages_[edge];
            total_sign ^= kExtrinsic < 0;
            if (const double kMagnitude = std::abs(kExtrinsic);
                kMagnitude < smallest_first) {
                smallest_second = smallest_first;
                smallest_first = kMagnitude;
                smallest_first_edge = edge;
            } else if (kMagnitude < smallest_second)
                smallest_second = kMagnitude;
        }

        for (size_t edge = tanner_matrix_.check_to_variable.offsets[cn];
             edge < tanner_matrix_.check_to_variable.offsets[cn + 1]; edge++) {
            const size_t kVariable =
                tanner_matrix_.check_to_variable.neighbors[edge];
            const double kExtrinsic = (*posterior_llr_)[kVariable] -
                                      check_to_variable_messages_[edge];
            const double kMagnitude =
                edge == smallest_first_edge ? smallest_second : smallest_first;
            const bool kOutputSign = total_sign ^ (kExtrinsic < 0);
            check_to_variable_messages_[edge] =
                nms_scale_ * (kOutputSign ? -kMagnitude : kMagnitude);
        }
    }

    *posterior_llr_ = channel_llr_;
    for (size_t cn = 0; cn < tanner_matrix_.height; cn++)
        for (size_t edge = tanner_matrix_.check_to_variable.offsets[cn];
             edge < tanner_matrix_.check_to_variable.offsets[cn + 1]; edge++)
            (*posterior_llr_)[tanner_matrix_.check_to_variable
                                  .neighbors[edge]] +=
                check_to_variable_messages_[edge];
}

bool LdpcDecoder::SatisfiesParityChecks() const {
    const std::vector<bool> kCode = GetDecodedBits();

    for (size_t cn = 0; cn < tanner_matrix_.height; cn++) {
        bool sign = false;
        for (size_t index = tanner_matrix_.check_to_variable.offsets[cn];
             index < tanner_matrix_.check_to_variable.offsets[cn + 1]; index++)
            sign ^= kCode[tanner_matrix_.check_to_variable.neighbors[index]];
        if (sign) return false;
    }

    return true;
}
