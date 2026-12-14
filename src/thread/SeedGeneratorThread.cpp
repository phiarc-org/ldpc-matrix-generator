// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/thread/SeedGeneratorThread.cpp
// Seed generator thread.


#include <self/thread/SeedGeneratorThread.hpp>
#include <self/matrix/generator/LowerTriangular.hpp>

SeedGeneratorThread::SeedGeneratorThread(const Config& config, BlockingQueue<SeedRequest>& requests)
    : rng_(config.general.seed)
    , requests_(requests)
    , logger_("Seed Generator")
    , weight_(config.ldpc.row_width, config.ldpc.sigma, config.ldpc.width)
{
    lower_triangular::SetWeightGenerator(weight_);
}

void SeedGeneratorThread::Run()
{
    LOG_INFO(logger_, "Seed Generator Thread Started");

    SeedRequest request{};
    while (requests_.Pop(request))
    {
        LOG_TRACE(logger_, "Handle Seed Request");

        {
            std::lock_guard lock(*request.completion_mutex);

            *request.matrix_index_output = GenerateSeed(*request.seed_output);
            LOG_TRACE(logger_, "Get Seed Request index: {}, seed: {}", *request.matrix_index_output, *request.seed_output);

            *request.is_completed = true;
        }

        request.completion_cv->notify_one();
    }

    LOG_INFO(logger_, "Thread Stopped");
}

size_t SeedGeneratorThread::GenerateSeed(uint64_t& seed)
{
    seed = rng_();
    return index_++;
}
