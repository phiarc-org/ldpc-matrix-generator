// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/generate/GeneratorManagerThread.cpp
// Thread for generator manager.


#include <self/generate/GeneratorManagerThread.hpp>
#include <self/generate/method/LowerTriangular.hpp>

GeneratorManagerThread::GeneratorManagerThread(const Config& config, BlockingQueue<SeedRequest>& requests)
    : rng_(config.general.seed)
    , requests_(requests)
    , logger_("Generator")
    , weight_(config.ldpc.row_width, config.ldpc.sigma, config.ldpc.width)
{
    lower_triangular::Init(weight_);
}

void GeneratorManagerThread::Run(const std::stop_token& stop_token)
{
    LOG_INFO(logger_, "Generator Thread Started");

    SeedRequest request{};
    while (!stop_token.stop_requested() || requests_.Pop(request))
    {
        LOG_TRACE(logger_, "Handle Seed Request");

        {
            std::lock_guard lock(*request.mutex);

            *request.index = GetMatrixGenerateSeed(*request.seed);
            LOG_TRACE(logger_, "Get Seed Request index: {}, seed: {}", *request.index, *request.seed);

            *request.completed = true;
        }

        request.cv->notify_one();
    }

    LOG_INFO(logger_, "Thread Stopped");
}

size_t GeneratorManagerThread::GetMatrixGenerateSeed(uint64_t& seed)
{
    seed = rng_();
    return index_++;
}
