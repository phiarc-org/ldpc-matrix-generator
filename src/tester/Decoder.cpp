// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/tester/Decoder.cpp
// LDPC decoder.


#include <self/tester/Decoder.hpp>

LdpcDecoder::LdpcDecoder(const SparseMatrix& matrix, const double sigma, const double alpha)
    : decoder_matrix_(ToTannerMatrix(matrix))
    , encoder_matrix_(matrix)
    , frac_sigma_2_(1 / (sigma * sigma))
    , alpha_(alpha)
    , check_to_variable_messages_(matrix.adjacency_list.neighbors.size())
{}

std::vector<bool> LdpcDecoder::GetCode() const
{
    std::vector<bool> code;
    code.reserve(posterior_llr_->size());

    for (const double& llr : *posterior_llr_)
        code.push_back(llr < 0);

    return code;
}

void LdpcDecoder::Load(std::vector<double>& received_signal)
{
    posterior_llr_ = &received_signal;
    channel_llr_.resize(received_signal.size());
    for (size_t variable = 0; variable < received_signal.size(); variable++)
        channel_llr_[variable] = 2 * received_signal[variable] * frac_sigma_2_;
    received_signal = channel_llr_;
}

bool LdpcDecoder::Decode(const size_t max)
{
    std::ranges::fill(check_to_variable_messages_, 0);
    *posterior_llr_ = channel_llr_;
    size_t count = 0;
    while (count++ < max)
    {
        if (Check()) return true;
        DecodeStep();
    }
    return false;
}

void LdpcDecoder::DecodeStep()
{
    for (size_t cn = 0; cn < decoder_matrix_.height; cn++)
    {
        bool total_sign = false;
        double smallest_first = std::numeric_limits<double>::infinity();
        double smallest_second = std::numeric_limits<double>::infinity();
        size_t smallest_first_edge = std::numeric_limits<size_t>::max();
        for (size_t edge = decoder_matrix_.check_to_variable.offsets[cn]; edge < decoder_matrix_.check_to_variable.offsets[cn + 1]; edge++)
        {
            const size_t variable = decoder_matrix_.check_to_variable.neighbors[edge];
            const double extrinsic = (*posterior_llr_)[variable] - check_to_variable_messages_[edge];
            total_sign ^= extrinsic < 0;
            if (const double magnitude = std::abs(extrinsic); magnitude < smallest_first)
            {
                smallest_second = smallest_first;
                smallest_first = magnitude;
                smallest_first_edge = edge;
            }
            else if (magnitude < smallest_second)
                smallest_second = magnitude;
        }

        for (size_t edge = decoder_matrix_.check_to_variable.offsets[cn]; edge < decoder_matrix_.check_to_variable.offsets[cn + 1]; edge++)
        {
            const size_t variable = decoder_matrix_.check_to_variable.neighbors[edge];
            const double extrinsic = (*posterior_llr_)[variable] - check_to_variable_messages_[edge];
            const double magnitude = edge == smallest_first_edge ? smallest_second : smallest_first;
            const bool output_sign = total_sign ^ (extrinsic < 0);
            check_to_variable_messages_[edge] = alpha_ * (output_sign ? -magnitude : magnitude);
        }
    }

    *posterior_llr_ = channel_llr_;
    for (size_t cn = 0; cn < decoder_matrix_.height; cn++)
        for (size_t edge = decoder_matrix_.check_to_variable.offsets[cn]; edge < decoder_matrix_.check_to_variable.offsets[cn + 1]; edge++)
            (*posterior_llr_)[decoder_matrix_.check_to_variable.neighbors[edge]] += check_to_variable_messages_[edge];
}

bool LdpcDecoder::Check() const
{
    std::vector<bool> code = GetCode();

    for (size_t cn = 0; cn < decoder_matrix_.height; cn++)
    {
        bool sign = false;
        for (size_t index = decoder_matrix_.check_to_variable.offsets[cn]; index < decoder_matrix_.check_to_variable.offsets[cn + 1]; index++)
            sign ^= code[decoder_matrix_.check_to_variable.neighbors[index]];
        if (sign) return false;
    }

    return true;
}
