// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/command/commands/Replay.cpp
// Replay command.


#include <random>

#include <self/command/commands/Replay.hpp>
#include <self/matrix/methods/LowerTriangularOnlyRandom.hpp>

namespace commands::replay
{
    void Register(CLI::App& app, Arguments& arguments)
    {
        auto* command = app.add_subcommand(
            "replay",
            "Replay the Matrix by seed and index."
        );

        command->add_option(
            "seed",
            arguments.seed,
            "Seed used to replay the matrix."
        )->required();

        command->add_option("index",
            arguments.index,
            "Matrix index to replay."
        )->required();

        command->add_option("data",
            arguments.data_size,
            "Information bit length."
        )->required();

        command->add_option("check",
            arguments.check_size,
            "Parity bit length."
        )->required();
    }

    bool WasParsed(const CLI::App& app)
    {
        return app.get_subcommand("replay")->parsed();
    }

    void Run(const Arguments& arguments)
    {
        uint64_t seed;
        {
            std::mt19937_64 rng(arguments.seed);
            rng.discard(arguments.index);
            seed = rng();
        }
        std::mt19937_64 rng(seed);

        SparseMatrix matrix(arguments.data_size + arguments.check_size, arguments.check_size);

        //lower_triangular_only_random::Generate(matrix, rng);

        std::cout << std::format("{}", matrix) << std::endl;
    }
}
