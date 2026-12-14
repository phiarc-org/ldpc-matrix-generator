// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/matrix/generator/LowerTriangular.hpp
// Header for generator LowerTriangular Matrix.


#pragma once

#include <self/matrix/Matrix.hpp>
#include <self/util/GaussianGenerator.hpp>

namespace lower_triangular
{
    inline GaussianGenerator* lower_triangular_weight;
    void SetWeightGenerator(GaussianGenerator& weight_generator);
    void Generate(SparseMatrix& matrix, std::mt19937_64& rng);
}
