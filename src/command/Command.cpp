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
#include <self/command/commands/Head.hpp>
#include <self/command/commands/List.hpp>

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

    commands::replay::Arguments arguments_replay;
    commands::replay::Register(app, arguments_replay);

    commands::list::Arguments arguments_list;
    commands::list::Register(app, arguments_list);

    commands::head::Arguments arguments_head;
    commands::head::Register(app, arguments_head);

    CLI11_PARSE(app, argc, argv);

    if (commands::replay::WasParsed(app)) commands::replay::Run(arguments_replay);
    else if (commands::list::WasParsed(app)) commands::list::Run(arguments_list);
    else if (commands::head::WasParsed(app)) commands::head::Run(arguments_head);
}
