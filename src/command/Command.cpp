// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/command/Command.cpp
// Command entry point.


#include <CLI/CLI.hpp>

#include <format>

#include <project.hpp>
#include <self/command/commands/Analyze.hpp>
#include <self/command/commands/Export.hpp>
#include <self/command/commands/Head.hpp>
#include <self/command/commands/List.hpp>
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

    commands::analyze::Arguments arguments_analyze;
    commands::analyze::Register(app, arguments_analyze);

    commands::export_::Arguments arguments_export;
    commands::export_::Register(app, arguments_export);

    commands::head::Arguments arguments_head;
    commands::head::Register(app, arguments_head);

    commands::list::Arguments arguments_list;
    commands::list::Register(app, arguments_list);

    commands::replay::Arguments arguments_replay;
    commands::replay::Register(app, arguments_replay);

    CLI11_PARSE(app, argc, argv);

    if (commands::analyze::WasParsed(app)) commands::analyze::Run(arguments_analyze);
    else if (commands::export_::WasParsed(app)) commands::export_::Run(arguments_export);
    else if (commands::head::WasParsed(app)) commands::head::Run(arguments_head);
    else if (commands::list::WasParsed(app)) commands::list::Run(arguments_list);
    else if (commands::replay::WasParsed(app)) commands::replay::Run(arguments_replay);
}
