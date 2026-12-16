// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/core/RecordHeader.hpp
// Header for record metadata.


#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <toml++/toml.hpp>

#include <self/method/GenerateMethodType.hpp>

struct Config;

struct RecordHeader
{
    std::string_view version;
    uint64_t seed;
    GenerateMethodType method;
    size_t height;
    size_t width;
    double weight;
    double sigma;

    [[nodiscard]] static RecordHeader FromConfig(const Config& config);
    [[nodiscard]] toml::table ToTomlTable() const;
};
