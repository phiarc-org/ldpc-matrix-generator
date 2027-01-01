// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /src/Main.cpp
// Entrypoint for LDPC Matrix Generator.


#include <ctrlc/Exit.hpp>
#include <ctrlc/Notify.hpp>
#include <iostream>

#include <self/common/Config.hpp>
#include <self/common/Logger.hpp>
#include <self/core/TestData.hpp>
#include <self/thread/RecordThread.hpp>
#include <self/thread/SeedGeneratorThread.hpp>
#include <self/thread/WorkerThread.hpp>

int main(const int argc, char* argv[]) {
    bool is_failed = false;

    logger::InitLogger();
    Exit::Init();

    std::string path;
    if (argc <= 1)
        path = "config.toml";
    else
        path = argv[1];

    const std::expected<Config, std::string_view> config_result =
        Config::Load(path);
    if (!config_result) {
        std::cerr << std::format("Failed to load config: {}",
                                 config_result.error());
        is_failed = true;
        return EXIT_FAILURE;
    }
    const Config& config = *config_result;

    spdlog::set_level(config.general.log_level);

    ThreadLogger logger("Main");
    LOG_INFO(logger, "Starting LDPC Matrix Generator, with seed: {}",
             config.generation.matrix_seed);

    test_data::Init(config.test);
    LOG_DEBUG(logger, "Test data initialized");

    BlockingQueue<SeedRequest> seed_requests(config.general.seed_queue_size);
    BlockingQueue<RecordRequest> record_requests(
        config.general.record_queue_size);
    LOG_DEBUG(logger, "Queue initialized");

    SeedGeneratorThread seed_generator(config, seed_requests);
    LOG_DEBUG(logger, "Seed Generator thread initialized");

    RecordThread recorder(config, record_requests, is_failed);
    LOG_DEBUG(logger, "Record thread initialized");

    const GenerateMethod method = generate_method::Initialize(config);
    LOG_DEBUG(logger, "Initialize matrix generate method");

    std::vector<WorkerThread> workers;
    workers.reserve(config.general.workers);

    for (size_t i = 0; i < config.general.workers; i++)
        workers.emplace_back(i, config, method, seed_requests, record_requests);

    if (is_failed) return EXIT_FAILURE;

    std::jthread generator_thread(&SeedGeneratorThread::Run, &seed_generator);
    LOG_TRACE(logger, "Generator thread started");

    std::jthread recorder_thread(&RecordThread::Run, &recorder);
    LOG_TRACE(logger, "Record thread started");

    std::vector<std::jthread> worker_threads;
    worker_threads.reserve(workers.size());

    for (WorkerThread& thread : workers)
        worker_threads.emplace_back(
            [worker = &thread](const std::stop_token& stop_token) {
                worker->Run(stop_token);
            });
    LOG_DEBUG(logger, "Worker threads started");

    Notify::Ready();
    LOG_DEBUG(logger, "Notify Ready");

    Exit::Wait();
    LOG_INFO(logger, "Prepare to exit");

    for (std::jthread& worker_thread : worker_threads)
        worker_thread.request_stop();
    LOG_DEBUG(logger, "Worker thread be requested stop");

    for (std::jthread& worker_thread : worker_threads) worker_thread.join();
    LOG_INFO(logger, "Worker thread stopped");

    seed_requests.NotifyNoMorePushes();
    record_requests.NotifyNoMorePushes();
    LOG_INFO(logger, "Queue stopped");

    return EXIT_SUCCESS;
}
