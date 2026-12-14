// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/command/Command.cpp
// Command entry point.


#include <CLI/App.hpp>

#include <self/command/commands/Replay.hpp>

int main(const int argc, char* argv[])
{
    CLI::App app;

    commands::ReplayArguments replay_args;
    commands::RegisterReplay(app, replay_args);

    CLI11_PARSE(app, argc, argv);


}
