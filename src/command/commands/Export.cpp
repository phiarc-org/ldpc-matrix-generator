// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/command/commands/Export.cpp
// Export command.


#include <self/command/commands/Export.hpp>

#include <random>

#include <self/method/methods/LowerTriangularOnlyRandom.hpp>
#include <self/command/HeaderParser.hpp>
#include <self/core/RecordHeader.hpp>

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

        command->add_option(
            "out",
            arguments.out,
            "Path to the export file"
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

    void Run(const Arguments& arguments)
    {
        const std::string kHeaderPath = arguments.path + ".toml";

        std::expected<RecordHeader, std::string> header_result = header_parser::Parse(kHeaderPath);
        if (!header_result)
        {
            std::cerr << "Error parsing toml header: " << header_result.error() << std::endl;
            return;
        }
        const RecordHeader header = header_result.value();

        uint64_t seed;
        if (arguments.not_seed)
        {
            std::mt19937_64 rng(header.seed);
            rng.discard(arguments.index);
            seed = rng();
        } else
        {
            const std::string kSeedPath = arguments.path + ".seed";
            std::ifstream seed_file(kSeedPath, std::ios::binary);
            if (!seed_file.is_open())
            {
                std::cerr << kSeedPath << " open failed\n";
                return;
            }

            seed_file.seekg(static_cast<int64_t>(arguments.index * sizeof(uint64_t)));
            seed_file.read(reinterpret_cast<char*>(&seed), sizeof(uint64_t));

            if (seed_file.gcount() != sizeof(uint64_t) | seed_file.fail())
                std::cerr << "Read record seed file failed";
        }

        std::mt19937_64 rng(seed);

        SparseMatrix matrix(header.width, header.height);
        generate_method::Generate(header.method, matrix, rng);

        std::ofstream matrix_file;
        matrix_file.open(arguments.out, std::ios::binary);

        if (!matrix_file.is_open())
        {
            std::cerr << std::format("Could not open the ofstream {}\n", arguments.out);
            return;
        }

        for (size_t row_index = 0; row_index < matrix.height; row_index++)
            for (
                size_t index = matrix.adjacency_list.offsets[row_index];
                index < matrix.adjacency_list.offsets[row_index + 1];
                index++
            )
            {
                const uint64_t kValue =
                    matrix.adjacency_list.neighbors[index] + row_index * matrix.width;

                matrix_file.write(
                    reinterpret_cast<const char*>(
                        &kValue
                    ),
                    sizeof(uint64_t)
                );
            }
    }
}
