// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/matrix/generator/LowerTriangular.cpp
// Generate LowerTriangular Matrix.


#include <self/matrix/generator/LowerTriangular.hpp>

void lower_triangular::SetWeightGenerator(GaussianGenerator& weight_generator)
{
    lower_triangular_weight = &weight_generator;
}

void lower_triangular::Generate(SparseMatrix& matrix, std::mt19937_64& rng)
{
    matrix.adjacency_list.offsets.push_back(0);
    for (size_t row_number = 0; row_number < matrix.height; row_number++)
    {
        const size_t kRowStart = row_number * matrix.width;
        const size_t kRowLength = matrix.width + row_number + 1 - matrix.height;
        const size_t kWeight = std::ranges::min(
            kRowLength,
            lower_triangular_weight->GenerateInteger(rng)
        );

        matrix.adjacency_list.neighbors.reserve(matrix.adjacency_list.neighbors.size() + kWeight);

        matrix.adjacency_list.neighbors.push_back(kRowLength - 1);

        std::vector<size_t> indexes(kRowLength - 1);
        for (size_t i = 0; i < indexes.size(); i++)
            indexes[i] = i + kRowStart;

        for (size_t iteration_count = 1; iteration_count < kWeight; iteration_count++)
        {
            std::uniform_int_distribution<size_t> distribution(0, kRowLength - iteration_count);
            const size_t kLocation = distribution(rng);
            matrix.adjacency_list.neighbors.push_back(indexes[kLocation] - kRowStart);

            indexes[kLocation] = indexes.back();
            indexes.pop_back();
        }

        matrix.adjacency_list.offsets.push_back(matrix.adjacency_list.neighbors.size());
    }
}
