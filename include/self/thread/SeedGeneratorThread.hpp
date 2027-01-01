// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/thread/SeedGeneratorThread.hpp
// Header for seed generator thread.


#pragma once

#include <random>

#include <self/common/Config.hpp>
#include <self/common/Logger.hpp>
#include <self/core/request/SeedRequest.hpp>
#include <self/util/GaussianGenerator.hpp>
#include <self/util/Queue.hpp>

class SeedGeneratorThread {
   public:
    SeedGeneratorThread(const Config& config,
                        BlockingQueue<SeedRequest>& requests);

    void Run();

    size_t GenerateSeed(uint64_t& seed);

   private:
    std::mt19937_64 rng_;
    size_t index_ = 0;
    BlockingQueue<SeedRequest>& requests_;
    ThreadLogger logger_;

    GaussianGenerator weight_;
};
