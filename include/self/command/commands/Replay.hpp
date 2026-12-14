// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/command/commands/Replay.hpp
// Header for replay command.


#pragma once

#include <cstddef>
#include <cstdint>

#include <CLI/App.hpp>

namespace commands::replay
{
    struct Arguments
    {
        uint64_t seed{};
        size_t index{};
        size_t data_size{};
        size_t check_size{};
    };

    void Register(CLI::App& app, Arguments& arguments);
    bool WasParsed(const CLI::App& app);
    void Run(const Arguments& arguments);
}
