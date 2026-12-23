// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/core/TestData.hpp
// Header for test data.


#pragma once

#include <random>
#include <vector>

#include <self/common/Config.hpp>

namespace test_data
{
    inline std::vector<uint64_t> data{};
    inline std::vector<double> noise{};

    inline void Init(const Config::Test& config)
    {
        std::mt19937_64 rng(config.test_data_seed);

        data.reserve(config.data_word_count);
        noise.reserve(config.noise_sample_count);

        for (size_t i = 0; i < config.data_word_count; i++)
            data.push_back(rng());

        std::normal_distribution noise_dist(0.0, config.channel_noise_sigma);
        for (size_t i = 0; i < config.noise_sample_count; i++)
            noise.push_back(noise_dist(rng));
    }
}
