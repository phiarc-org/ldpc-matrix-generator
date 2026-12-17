// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/command/commands/Head.cpp
// Head command.


#include <self/command/commands/Head.hpp>

#include <self/core/RecordHeader.hpp>
#include <self/command/HeaderParser.hpp>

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

        std::cout << std::format(
            "Data Version {}\n"
            "Running Seed {}\n"
            "Generate Method {}\n"
            "Matrix Size {}*{}\n\n"
            "{} {}\n{}\n{}\n",
            header.version,
            header.seed,
            header.method,
            header.height,
            header.width,
            project::kProgramName,
            project::kVersion,
            project::kCopyright,
            project::kLicense
        );
    }
}
