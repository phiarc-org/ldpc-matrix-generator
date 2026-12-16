// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/command/commands/List.cpp
// List command.


#include <self/command/commands/List.hpp>

#include <fstream>
#include <iostream>

namespace commands::list
{
    void Register(CLI::App& app, Arguments& arguments)
    {
        auto* command = app.add_subcommand(
            "list",
            "Show the effect results of all matrices."
        );

        command->add_option(
            "path",
            arguments.path,
            "Path to the output file ( without last file extension )"
        )->required();
    }

    bool WasParsed(const CLI::App& app)
    {
        return app.get_subcommand("list")->parsed();
    }

    void Run(const Arguments& arguments)
    {
        const std::string toml_filename = arguments.path + ".toml";
        std::ifstream toml_file(toml_filename);
        if (!toml_file.is_open())
        {
            std::cerr << toml_filename << " open failed\n";
            return;
        }

        const std::string data_filename = arguments.path + ".data";
        std::ifstream data_file(data_filename, std::ios::binary);
        if (!data_file.is_open())
        {
            std::cerr << data_filename << " open failed\n";
            return;
        }
    }
}
