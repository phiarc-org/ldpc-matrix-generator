// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/core/encode/EncodeMethod.hpp
// Header for encoding method type.


#pragma once

#include <self/method/GenerateMethodType.hpp>

enum class EncodeMethod
{
    LowerTriangular,
    Common,
};

inline EncodeMethod GetEncodeMethod(const GenerateMethodType& method)
{
    if (method == GenerateMethodType::LowerTriangularOnlyRandom)
        return EncodeMethod::LowerTriangular;

    return EncodeMethod::Common;
}
