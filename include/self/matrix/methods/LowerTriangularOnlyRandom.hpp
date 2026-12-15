// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/matrix/methods/LowerTriangularOnlyRandom.hpp
// Header for random lower-triangular matrix generation.


#pragma once

#include <self/matrix/Matrix.hpp>
#include <self/util/GaussianGenerator.hpp>

namespace lower_triangular_only_random
{
    void Generate(SparseMatrix& matrix, std::mt19937_64& rng, const GaussianGenerator& gaussian_generator);
}
