// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/command/commands/Analyze.hpp
// Header for analyze command.


#pragma once

#include <CLI/App.hpp>

namespace commands::analyze {
struct Arguments {
    std::string path;
};

void Register(CLI::App& app, Arguments& arguments);
bool WasParsed(const CLI::App& app);
void Run(const Arguments& arguments);

constexpr std::array<double, 8> kPercentLocation = {0,  1,  5,  10,
                                                    25, 50, 75, 100};
}  // namespace commands::analyze
