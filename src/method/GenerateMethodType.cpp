// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/method/GenerateMethodType.cpp
// Matrix generation method type.


#include <self/method/GenerateMethodType.hpp>

GenerateMethodType ParseGenerateMethodType(const std::string_view name)
{
    if (name == "lower_triangular_only_random")
        return GenerateMethodType::LowerTriangularOnlyRandom;

    return GenerateMethodType::Unknown;
}
