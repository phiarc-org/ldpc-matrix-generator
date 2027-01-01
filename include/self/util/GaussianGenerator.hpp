// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/util/GaussianGenerator.hpp
// Header for Gaussian integer generator.


#pragma once

#include <algorithm>
#include <cmath>
#include <random>

class GaussianGenerator {
   public:
    GaussianGenerator(const double center, const double sigma,
                      const size_t max_weight)
        : distribution_(center, sigma),
          max_weight_(static_cast<double>(max_weight)) {}

    size_t GenerateInteger(std::mt19937_64& rng) const {
        std::normal_distribution distribution(distribution_.param());
        const double kValue = distribution(rng);

        const double kRounded = std::round(kValue);

        return static_cast<size_t>(
            std::clamp<double>(kRounded, 0, max_weight_));
    }

   private:
    std::normal_distribution<> distribution_;
    double max_weight_;
};
