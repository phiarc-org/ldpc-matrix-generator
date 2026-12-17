// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/command/commands/Head.cpp
// Head command.


#include <self/command/commands/Head.hpp>

namespace commands::head
{
    void Register(CLI::App& app, Arguments& arguments)
    {
        auto* command = app.add_subcommand(
            "head",
            "Show the metadata for Header File."
        );

        command->add_option(
            "path",
            arguments.path,
            "Path to the output file ( without last file extension )"
        )->required();
    }

    bool WasParsed(const CLI::App& app)
    {
        return app.get_subcommand("head")->parsed();
    }

    void Run(const Arguments&)
    {}
}
