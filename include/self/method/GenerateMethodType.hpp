// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/method/GenerateMethodType.hpp
// Header for matrix generation method type.


#pragma once

#include <format>
#include <string_view>

enum class GenerateMethodType {
    Unknown,
    LowerTriangularOnlyRandom,
};

namespace generate_method_type {
inline std::string_view ToString(const GenerateMethodType& type) {
    if (type == GenerateMethodType::LowerTriangularOnlyRandom)
        return "lower_triangular_only_random";
    return "unknown";
}
}  // namespace generate_method_type

GenerateMethodType ParseGenerateMethodType(std::string_view name);

template <>
struct std::formatter<GenerateMethodType, char>
    : std::formatter<std::string_view> {
    template <typename FormatContext>
    auto format(const GenerateMethodType& type, FormatContext& context) const {
        return std::formatter<std::string_view>::format(
            generate_method_type::ToString(type), context);
    }
};
