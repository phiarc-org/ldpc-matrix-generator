// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/command/commands/Replay.cpp
// Replay command.


#include <self/command/commands/Replay.hpp>

namespace commands
{
    void RegisterReplay(CLI::App& app, ReplayArguments& arguments)
    {
        auto* command = app.add_subcommand(
            "replay",
            "Replay the Matrix by seed and index."
        );

        command->add_option(
            "seed",
            arguments.seed,
            "Seed used to replay the matrix."
        )->required();

        command->add_option("index",
            arguments.index,
            "Matrix index to replay."
        )->required();
    }
}
