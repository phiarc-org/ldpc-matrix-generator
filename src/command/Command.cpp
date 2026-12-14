// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/command/Command.cpp
// Command entry point.


#include <CLI/CLI.hpp>

#include <format>

#include <project.hpp>
#include <self/command/commands/Replay.hpp>

int main(const int argc, char* argv[])
{
    CLI::App app;

    app.footer(std::format(
        "\n{} {}\n{}\n{}",
        project::kProgramName,
        project::kVersion,
        project::kCopyright,
        project::kLicense
    ));

    app.set_version_flag(
        "--version",
        [] {
            return std::format(
                "{} {}\n{}\n{}",
                project::kProgramName,
                project::kVersion,
                project::kCopyright,
                project::kLicense
            );
        }
    );

    commands::replay::Arguments arguments;
    commands::replay::Register(app, arguments);

    CLI11_PARSE(app, argc, argv);

    if (commands::replay::WasParsed(app)) commands::replay::Run(arguments);
}
