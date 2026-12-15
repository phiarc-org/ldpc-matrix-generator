// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/method/methods/LowerTriangularOnlyRandom.hpp
// Header for random lower-triangular matrix generation.


#pragma once

#include <self/matrix/Matrix.hpp>
#include <self/util/GaussianGenerator.hpp>

struct LowerTriangularOnlyRandom
{
    const GaussianGenerator gaussian_generator;

    LowerTriangularOnlyRandom(double center, double sigma, size_t max_weight);
    void Generate(SparseMatrix& matrix, std::mt19937_64 rng) const;
};
