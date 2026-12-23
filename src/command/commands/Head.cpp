// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/command/commands/Head.cpp
// Head command.


#include <self/command/commands/Head.hpp>

#include <project.hpp>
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

        std::expected<RecordHeader, std::string> header_result = header_parser::Parse(kHeaderPath);
        if (!header_result)
        {
            std::cerr << "Error parsing toml header: " << header_result.error() << std::endl;
            return;
        }
        auto [version, seed, method, height, width] = header_result.value();

        std::cout << std::format(
            "Data Version {}\n"
            "Running Seed {}\n"
            "Generate Method {}\n"
            "Matrix Size {}*{}\n\n"
            "{} {}\n{}\n{}\n",
            version,
            seed,
            generate_method::GetType(method),
            height,
            width,
            project::kProgramName,
            project::kVersion,
            project::kCopyright,
            project::kLicense
        );
    }
}
