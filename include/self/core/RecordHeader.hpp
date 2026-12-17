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
#include <toml++/toml.hpp>

#include <project.hpp>
#include <self/util/VersionParse.hpp>
#include <self/method/GenerateMethod.hpp>

struct Config;

struct RecordHeader
{
    VersionNumber version = project::kVersionNumber;
    uint64_t seed{};
    GenerateMethod method;
    size_t height{};
    size_t width{};

    [[nodiscard]] static RecordHeader FromConfig(const Config& config);
    [[nodiscard]] toml::table ToTomlTable() const;
};
