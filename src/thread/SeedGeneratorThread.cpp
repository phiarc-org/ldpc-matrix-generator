// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /src/thread/SeedGeneratorThread.cpp
// Seed generator thread.


#include <self/thread/SeedGeneratorThread.hpp>

#include <self/method/methods/LowerTriangularOnlyRandom.hpp>

SeedGeneratorThread::SeedGeneratorThread(const Config& config,
                                         BlockingQueue<SeedRequest>& requests)
    : rng_(config.generation.matrix_seed),
      requests_(requests),
      logger_("Seed Generator"),
      weight_(config.generation.row_weight_center,
              config.generation.row_weight_standard_deviation,
              config.generation.matrix_width) {}

void SeedGeneratorThread::Run() {
    LOG_INFO(logger_, "Seed Generator Thread Started");

    SeedRequest request{};
    while (requests_.Pop(request)) {
        LOG_TRACE(logger_, "Handling Seed Request");

        {
            std::lock_guard lock(*request.completion_mutex);

            *request.matrix_index_output = GenerateSeed(*request.seed_output);
            LOG_TRACE(logger_, "Generated seed for request {}: {}",
                      *request.matrix_index_output, *request.seed_output);

            *request.is_completed = true;
        }

        request.completion_cv->notify_one();
    }

    LOG_INFO(logger_, "Thread Stopped");
}

size_t SeedGeneratorThread::GenerateSeed(uint64_t& seed) {
    seed = rng_();
    return index_++;
}
