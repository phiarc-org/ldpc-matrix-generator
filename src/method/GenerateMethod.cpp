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
    if (config.ldpc.generate_method == GenerateMethodType::LowerTriangularOnlyRandom)
        return LowerTriangularOnlyRandom(config.ldpc.weight, config.ldpc.sigma, config.ldpc.width);

    std::unreachable();
}
