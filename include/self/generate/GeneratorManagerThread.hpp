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
#include <self/generate/random/Gaussian.hpp>
#include <self/log/Logger.hpp>
#include <self/conf/Config.hpp>

class GeneratorManagerThread
{
public:
    GeneratorManagerThread(
        const Config& config,
        BlockingQueue<SeedRequest>& requests
    );

    void Run(const std::stop_token& stop_token);

    size_t GetMatrixGenerateSeed(uint64_t& seed);

private:
    std::mt19937_64 rng_;
    size_t index_ = 0;
    BlockingQueue<SeedRequest>& requests_;
    ThreadLogger logger_;

    GaussianWeight weight_;
};
