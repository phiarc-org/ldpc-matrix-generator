// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/command/commands/List.hpp
// Header for list command.


#pragma once

#include <CLI/App.hpp>
#include <string>

namespace commands::list {
struct Arguments {
    std::string path;
};

void Register(CLI::App& app, Arguments& arguments);
bool WasParsed(const CLI::App& app);
void Run(const Arguments& arguments);
}  // namespace commands::list
