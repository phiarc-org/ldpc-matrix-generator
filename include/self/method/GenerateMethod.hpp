// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/method/GenerateMethod.hpp
// Header for matrix generation method.


#pragma once

#include <expected>
#include <string>
#include <variant>

#include <self/method/methods/LowerTriangularOnlyRandom.hpp>
#include <self/common/Config.hpp>

using GenerateMethod = std::variant<
    LowerTriangularOnlyRandom
>;

namespace generate_method
{
    GenerateMethod Initialize(const Config& config);
    GenerateMethodType GetType(const GenerateMethod& method);
    std::expected<GenerateMethod, std::string> FromToml(
        const toml::table& table,
        GenerateMethodType type
    );
    [[nodiscard]] toml::table ToTomlTable(const GenerateMethod& method);

    inline void Generate(const GenerateMethod& method, SparseMatrix& matrix, std::mt19937_64 rng)
    {
        std::visit(
            [&](const auto& value)
            {
                value.Generate(matrix, rng);
            },
            method
        );
    }
}
