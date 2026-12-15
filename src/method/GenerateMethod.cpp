// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/method/GenerateMethod.cpp
// Matrix generation method.


#include <self/method/GenerateMethod.hpp>

GenerateMethod generate_method::Initialize(const Config& config)
{
    if (config.generation.method == GenerateMethodType::LowerTriangularOnlyRandom)
        return LowerTriangularOnlyRandom(
            config.generation.row_weight_center,
            config.generation.row_weight_standard_deviation,
            config.generation.matrix_width
        );

    std::unreachable();
}
