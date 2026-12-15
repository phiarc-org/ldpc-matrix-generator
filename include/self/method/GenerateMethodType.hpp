// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/method/GenerateMethodType.hpp
// Header for matrix generation method type.


#pragma once

#include <string_view>

enum class GenerateMethodType
{
    Unknown,
    LowerTriangularOnlyRandom,
};

GenerateMethodType ParseGenerateMethodType(std::string_view name);
