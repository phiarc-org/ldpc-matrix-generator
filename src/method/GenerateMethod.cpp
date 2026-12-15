// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/method/GenerateMethod.cpp
// Matrix generation method.


#include <self/method/GenerateMethod.hpp>

GenerateMethodType ParseGenerateMethodType(const std::string_view name)
{
    if (name == "lower_triangular_only_random")
        return GenerateMethodType::LowerTriangularOnlyRandom;

    return GenerateMethodType::Unknown;
}
