// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/matrix/GenerateMethod.hpp
// Header for matrix generation method.


#pragma once

#include <string_view>

enum class GenerateMethod
{
    Unknown,
    LowerTriangularOnlyRandom,
};

GenerateMethod ParseGenerateMethod(std::string_view name);
