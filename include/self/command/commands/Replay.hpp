// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/command/commands/Replay.hpp
// Header for replay command.


#pragma once

#include <CLI/App.hpp>
#include <cstddef>
#include <cstdint>

namespace commands::replay {
struct Arguments {
    size_t index{};
    std::string path;
    bool not_seed;
};

void Register(CLI::App& app, Arguments& arguments);
bool WasParsed(const CLI::App& app);
void Run(const Arguments& arguments);
}  // namespace commands::replay
