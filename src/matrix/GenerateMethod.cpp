// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/matrix/GenerateMethod.cpp
// Matrix generation method.


#include <self/matrix/GenerateMethod.hpp>

GenerateMethod ParseGenerateMethod(const std::string_view name)
{
    if (name == "lower_triangular_only_random")
        return GenerateMethod::LowerTriangularOnlyRandom;

    return GenerateMethod::Unknown;
}
