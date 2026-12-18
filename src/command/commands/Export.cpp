// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/command/commands/Export.cpp
// Export command.


#include <self/command/commands/Export.hpp>

namespace commands::export_
{
    void Register(CLI::App& app, Arguments& arguments)
    {
        auto* command = app.add_subcommand(
            "export",
            "Export the Matrix by seed and index."
        );

        command->add_option(
            "path",
            arguments.path,
            "Path to the output file ( without last file extension )"
        )->required();

        command->add_option("index",
            arguments.index,
            "Matrix index to replay."
        )->required();

        command->add_flag(
            "--not-seed",
            arguments.not_seed,
            "Don't use the Seed file"
        );
    }

    bool WasParsed(const CLI::App& app)
    {
        return app.get_subcommand("export")->parsed();
    }

    void Run(const Arguments&)
    {}
}
