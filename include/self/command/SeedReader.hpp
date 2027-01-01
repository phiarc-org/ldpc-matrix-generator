// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/command/SeedReader.hpp
// Header for seed reader.


#pragma once

#include <cstdint>
#include <expected>
#include <optional>
#include <string>

namespace seed_reader {
std::expected<uint64_t, std::string_view> GetSeed(
    const uint64_t& initial_seed, const size_t& index,
    const std::optional<std::string>& seed_file_path);
}  // namespace seed_reader
