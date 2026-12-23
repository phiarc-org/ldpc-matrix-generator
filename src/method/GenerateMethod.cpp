// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/method/GenerateMethod.cpp
// Matrix generation method.


#include <self/method/GenerateMethod.hpp>

#include <type_traits>
#include <utility>

namespace generate_method
{
    GenerateMethod Initialize(const Config& config)
    {
        if (config.generation.method == GenerateMethodType::LowerTriangularOnlyRandom)
            return LowerTriangularOnlyRandom(
                config.generation.row_weight_center,
                config.generation.row_weight_standard_deviation,
                config.generation.matrix_width
            );

        std::unreachable();
    }

    GenerateMethodType GetType(const GenerateMethod& method)
    {
        return std::visit(
            []<typename T>(const T&)
            {
                using Method = std::decay_t<T>;
                if constexpr (std::is_same_v<Method, LowerTriangularOnlyRandom>)
                    return GenerateMethodType::LowerTriangularOnlyRandom;
                else
                    return GenerateMethodType::Unknown;
            },
            method
        );
    }

    std::expected<GenerateMethod, std::string> FromToml(
        const toml::table& table,
        const GenerateMethodType type
    )
    {
        if (type == GenerateMethodType::LowerTriangularOnlyRandom)
        {
            auto method = LowerTriangularOnlyRandom::FromToml(table);
            if (!method)
                return std::unexpected(method.error());
            return GenerateMethod{std::move(method.value())};
        }

        return std::unexpected(std::string("Unsupported generation method type."));
    }

    toml::table ToTomlTable(const GenerateMethod& method)
    {
        return std::visit(
            [](const auto& method_parameters)
            {
                return method_parameters.ToTomlTable();
            },
            method
        );
    }
}
