// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/generate/GeneratorManagerThread.hpp
// Header for generator manager thread.


#pragma once

#include <random>

#include <self/util/Queue.hpp>
#include <self/generate/random/SeedRequest.hpp>
#include <self/util/GaussianGenerator.hpp>
#include <self/common/Logger.hpp>
#include <self/common/Config.hpp>

class GeneratorManagerThread
{
public:
    GeneratorManagerThread(
        const Config& config,
        BlockingQueue<SeedRequest>& requests
    );

    void Run();

    size_t GetMatrixGenerateSeed(uint64_t& seed);

private:
    std::mt19937_64 rng_;
    size_t index_ = 0;
    BlockingQueue<SeedRequest>& requests_;
    ThreadLogger logger_;

    GaussianGenerator weight_;
};
