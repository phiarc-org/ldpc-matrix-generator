// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/generate/method/LowerTriangular.hpp
// Header for generator LowerTriangular Matrix.


#pragma once

#include <self/generate/Matrix.hpp>
#include <self/generate/random/Gaussian.hpp>

namespace lower_triangular
{
    inline GaussianWeight* lower_triangular_weight;
    void Init(GaussianWeight& weight);
    void Fill(SparseMatrix& matrix, std::mt19937_64& rng);
}
