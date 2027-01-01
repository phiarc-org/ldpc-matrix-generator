// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/method/methods/LowerTriangularOnlyRandom.hpp
// Header for random lower-triangular matrix generation.


#pragma once

#include <expected>
#include <toml++/toml.hpp>

#include <self/matrix/Matrix.hpp>
#include <self/util/GaussianGenerator.hpp>

struct LowerTriangularOnlyRandom {
    const double center;
    const double sigma;
    const size_t max_weight;
    const GaussianGenerator gaussian_generator;

    LowerTriangularOnlyRandom(double center, double sigma, size_t max_weight);
    void Generate(SparseMatrix& matrix, std::mt19937_64 rng) const;

    static std::expected<LowerTriangularOnlyRandom, std::string> FromToml(
        const toml::table& table);
    [[nodiscard]] toml::table ToTomlTable() const;
};
