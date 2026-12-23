// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/command/commands/Export.hpp
// Header for export command.


#pragma once

#include <CLI/App.hpp>

namespace commands::export_
{
    struct Arguments
    {
        size_t index;
        std::string path;
        std::string out;
        bool not_seed;
    };

    void Register(CLI::App& app, Arguments& arguments);
    bool WasParsed(const CLI::App& app);
    void Run(const Arguments& arguments);
}
