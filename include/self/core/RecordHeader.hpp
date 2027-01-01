// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/core/RecordHeader.hpp
// Header for record metadata.


#pragma once

#include <cstddef>
#include <cstdint>
#include <phiarc/version/VersionNumber.hpp>
#include <toml++/toml.hpp>

#include <self/method/GenerateMethod.hpp>

struct Config;

struct RecordHeader {
    VersionNumber version;
    uint64_t seed;
    GenerateMethod method;
    size_t height;
    size_t width;

    [[nodiscard]] static RecordHeader FromConfig(const Config& config);
    [[nodiscard]] toml::table ToTomlTable() const;
};
