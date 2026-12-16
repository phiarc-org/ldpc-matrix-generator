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
#include <project.hpp>

#include <self/command/HeaderParser.hpp>
#include <self/core/RecordHeader.hpp>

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
        const std::string kHeaderPath = arguments.path + ".toml";
        RecordHeader header;
        if (std::expected<RecordHeader, std::string> result = header_parser::Parse(kHeaderPath); result)
            header = result.value();
        else
        {
            std::cerr << "Error parsing toml header: " << result.error() << std::endl;
            return;
        }

        if (std::expected<void, std::string> result = header_parser::IsCompatibleVersion(header.version); !result)
        {
            std::cerr << result.error() << std::endl;
            return;
        }

        const std::string kDataPath = arguments.path + ".data";
        std::ifstream data_file(kDataPath, std::ios::binary);
        if (!data_file.is_open())
        {
            std::cerr << kDataPath << " open failed\n";
            return;
        }
    }
}
