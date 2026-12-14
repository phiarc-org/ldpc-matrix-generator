// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/tester/TestData.hpp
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
        std::mt19937_64 rng(config.seed);

        data.reserve(config.length);
        noise.reserve(config.noise_length);

        for (size_t i = 0; i < config.length; i++)
            data.push_back(rng());

        std::normal_distribution noise_dist(0.0, config.sigma);
        for (size_t i = 0; i < config.noise_length; i++)
            noise.push_back(noise_dist(rng));
    }
}
