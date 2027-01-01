// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /src/method/methods/LowerTriangularOnlyRandom.cpp
// Generate a random lower-triangular matrix.


#include <self/method/methods/LowerTriangularOnlyRandom.hpp>

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>

LowerTriangularOnlyRandom::LowerTriangularOnlyRandom(const double center,
                                                     const double sigma,
                                                     const size_t max_weight)
    : center(center),
      sigma(sigma),
      max_weight(max_weight),
      gaussian_generator(center, sigma, max_weight) {}

void LowerTriangularOnlyRandom::Generate(SparseMatrix& matrix,
                                         std::mt19937_64 rng) const {
    matrix.adjacency_list.offsets.push_back(0);
    for (size_t row_number = 0; row_number < matrix.height; row_number++) {
        const size_t kRowLength = matrix.width + row_number - matrix.height;
        const size_t kWeight = std::clamp<size_t>(
            gaussian_generator.GenerateInteger(rng), 2, kRowLength + 1);

        matrix.adjacency_list.neighbors.reserve(
            matrix.adjacency_list.neighbors.size() + kWeight);

        matrix.adjacency_list.neighbors.push_back(kRowLength);

        std::vector<size_t> indexes(kRowLength);
        for (size_t i = 0; i < indexes.size(); i++) indexes[i] = i;

        for (size_t iteration_count = 1; iteration_count < kWeight;
             iteration_count++) {
            std::uniform_int_distribution<size_t> distribution(
                0, kRowLength - iteration_count);
            const size_t kLocation = distribution(rng);
            matrix.adjacency_list.neighbors.push_back(indexes[kLocation]);

            indexes[kLocation] = indexes.back();
            indexes.pop_back();
        }

        matrix.adjacency_list.offsets.push_back(
            matrix.adjacency_list.neighbors.size());
    }
}

std::expected<LowerTriangularOnlyRandom, std::string>
LowerTriangularOnlyRandom::FromToml(const toml::table& table) {
    const auto center = table["Center"].value<double>();
    if (!center)
        return std::unexpected(std::string("Center is missing or invalid."));

    const auto sigma = table["Sigma"].value<double>();
    if (!sigma)
        return std::unexpected(std::string("Sigma is missing or invalid."));

    const auto max_weight = table["MaxWeight"].value<int64_t>();
    if (!max_weight || max_weight.value() < 0 ||
        !std::in_range<size_t>(max_weight.value()))
        return std::unexpected(std::string("MaxWeight is missing or invalid."));

    return LowerTriangularOnlyRandom(center.value(), sigma.value(),
                                     static_cast<size_t>(max_weight.value()));
}

toml::table LowerTriangularOnlyRandom::ToTomlTable() const {
    toml::table table;
    table.insert("Center", center);
    table.insert("Sigma", sigma);
    table.insert("MaxWeight", static_cast<int64_t>(max_weight));
    return table;
}
