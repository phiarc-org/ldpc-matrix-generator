// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/util/VersionParse.hpp
// Header for version parsing.


#pragma once

#include <charconv>
#include <compare>
#include <cstddef>
#include <expected>
#include <format>
#include <string>
#include <string_view>
#include <system_error>

class VersionNumber
{
public:
    [[nodiscard]] constexpr static std::expected<VersionNumber, std::string> Parse(const std::string_view version)
    {
        const size_t kFirstSeparator = version.find('.');
        if (kFirstSeparator == std::string_view::npos)
            return std::unexpected(std::string("Version must contain three numeric components."));

        const size_t kSecondSeparator = version.find('.', kFirstSeparator + 1);
        if (kSecondSeparator == std::string_view::npos)
            return std::unexpected(std::string("Version must contain three numeric components."));

        const auto major = ParseComponent(version.substr(0, kFirstSeparator));
        if (!major) return std::unexpected(major.error());

        const auto minor = ParseComponent(version.substr(kFirstSeparator + 1, kSecondSeparator - kFirstSeparator - 1));
        if (!minor) return std::unexpected(minor.error());

        const auto patch = ParseComponent(version.substr(kSecondSeparator + 1));
        if (!patch) return std::unexpected(patch.error());

        return VersionNumber(major.value(), minor.value(), patch.value());
    }

    [[nodiscard]] constexpr std::string ToString() const
    {
        return std::format("{}.{}.{}", major_, minor_, patch_);
    }

    auto operator<=>(const VersionNumber&) const = default;

private:
    constexpr VersionNumber(const size_t major, const size_t minor, const size_t patch)
        : major_(major)
        , minor_(minor)
        , patch_(patch)
    {}

    constexpr static std::expected<size_t, std::string> ParseComponent(const std::string_view component)
    {
        if (component.empty())
            return std::unexpected(std::string("Version components must be unsigned integers."));

        size_t value{};
        const auto [end, error] = std::from_chars(
            component.data(), component.data() + component.size(), value
        );
        if (error != std::errc{} || end != component.data() + component.size())
            return std::unexpected(std::string("Version components must be unsigned integers."));

        return value;
    }

    size_t major_{};
    size_t minor_{};
    size_t patch_{};
};

template<>
struct std::formatter<VersionNumber, char> : std::formatter<std::string>
{
    template<typename FormatContext>
    auto format(const VersionNumber& version, FormatContext& context) const
    {
        return std::formatter<std::string>::format(version.ToString(), context);
    }
};

namespace version_number
{
;
}
