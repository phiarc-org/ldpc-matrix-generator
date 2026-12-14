// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/util/GaussianGenerator.hpp
// Header for Gaussian integer generator.


#pragma once

#include <algorithm>
#include <cmath>
#include <random>

class GaussianGenerator
{
public:
    GaussianGenerator(const double center, const double sigma, const size_t max_weight)
        : distribution_(center, sigma),
          max_weight_(max_weight)
    {}

    size_t GenerateInteger(std::mt19937_64& rng) const
    {
        std::normal_distribution distribution(distribution_.param());
        const double kValue = distribution(rng);

        const auto kRounded = static_cast<size_t>(std::round(kValue));

        return std::clamp<size_t>(kRounded, 0, max_weight_);
    }

private:
    std::normal_distribution<> distribution_;
    size_t max_weight_;
};
