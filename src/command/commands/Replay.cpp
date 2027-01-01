// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /src/command/commands/Replay.cpp
// Replay command.


#include <self/command/commands/Replay.hpp>

#include <random>

#include <self/command/HeaderParser.hpp>
#include <self/command/SeedReader.hpp>
#include <self/core/RecordHeader.hpp>
#include <self/method/methods/LowerTriangularOnlyRandom.hpp>

namespace commands::replay {
void Register(CLI::App& app, Arguments& arguments) {
    auto* command =
        app.add_subcommand("replay", "Replay the Matrix by seed and index.");

    command
        ->add_option("path", arguments.path,
                     "Path to the output file ( without last file extension )")
        ->required();

    command->add_option("index", arguments.index, "Matrix index to replay.")
        ->required();

    command->add_flag("--not-seed", arguments.not_seed,
                      "Don't use the Seed file");
}

bool WasParsed(const CLI::App& app) {
    return app.get_subcommand("replay")->parsed();
}

void Run(const Arguments& arguments) {
    const std::string kHeaderPath = arguments.path + ".toml";

    std::expected<RecordHeader, std::string> header_result =
        header_parser::Parse(kHeaderPath);
    if (!header_result) {
        std::cerr << "Error parsing toml header: " << header_result.error()
                  << std::endl;
        return;
    }
    const RecordHeader header = header_result.value();

    std::optional<std::string> seed_path;
    if (arguments.not_seed)
        seed_path = std::nullopt;
    else
        seed_path = arguments.path + ".seed";

    const auto seed =
        seed_reader::GetSeed(header.seed, arguments.index, seed_path);
    if (!seed) {
        std::cerr << seed.error();
        return;
    }

    std::mt19937_64 rng(seed.value());

    SparseMatrix matrix(header.width, header.height);
    generate_method::Generate(header.method, matrix, rng);

    std::cout << std::format("{}", matrix) << std::endl;
}
}  // namespace commands::replay
