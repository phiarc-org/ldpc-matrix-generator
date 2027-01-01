// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /src/command/SeedReader.cpp
// Seed reader and replayer.


#include <self/command/SeedReader.hpp>

#include <fstream>
#include <random>

std::expected<uint64_t, std::string_view> seed_reader::GetSeed(
    const uint64_t& initial_seed, const size_t& index,
    const std::optional<std::string>& seed_file_path) {
    uint64_t seed;
    if (seed_file_path.has_value()) {
        std::ifstream seed_file(seed_file_path.value(), std::ios::binary);
        if (!seed_file.is_open())
            return std::unexpected("Seed file open failed.");

        seed_file.seekg(static_cast<int64_t>(index * sizeof(uint64_t)));
        seed_file.read(reinterpret_cast<char*>(&seed), sizeof(uint64_t));

        if (seed_file.fail() || seed_file.gcount() != sizeof(uint64_t))
            return std::unexpected("Read record seed file failed");
    } else {
        std::mt19937_64 rng(initial_seed);
        rng.discard(index);
        seed = rng();
    }
    return seed;
}
