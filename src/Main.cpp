// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/Main.cpp
// Entrypoint for LDPC Matrix Generator.

#include <ctrlc/CtrlC.hpp>

#include <self/log/Logger.hpp>
#include <self/generate/GeneratorManagerThread.hpp>
#include <self/thread/WorkerThread.hpp>
#include <self/conf/Config.hpp>
#include <self/tester/TestData.hpp>
#include <self/thread/RecordThread.hpp>

int main(const int argc, char* argv[])
{
    logger::InitLogger();
    CtrlC::Init();

    std::string path;
    if (argc <= 1) path = "config.toml";
    else path = argv[1];
    Config config(path);

    spdlog::set_level(config.general.log_level);

    ThreadLogger logger("Main");
    LOG_INFO(logger, "Starting LDPC Matrix Generator.");

    LOG_INFO(logger, "Running seed: {}", config.general.seed);

    test_data::Init(config.test);
    LOG_DEBUG(logger, "Test data initialized");

    BlockingQueue<SeedRequest> seed_queue(config.general.seed_queue_size);
    BlockingQueue<RecordRequest> record_queue(config.general.record_queue_size);

    LOG_DEBUG(logger, "Queue initialized");

    GeneratorManagerThread generator(config, seed_queue);
    std::jthread generator_thread([generator_manager = &generator](const std::stop_token& stop_token)
    {
        generator_manager->Run(stop_token);
    });
    LOG_DEBUG(logger, "Generator thread started");

    RecordThread recorder(config, record_queue);
    std::jthread recorder_thread([record_thread = &recorder](const std::stop_token& stop_token)
    {
        record_thread->Run(stop_token);
    });
    LOG_DEBUG(logger, "Record thread started");

    std::vector<WorkerThread> workers;
    workers.reserve(config.general.workers);

    for (size_t i = 0; i < config.general.workers; i++)
        workers.emplace_back(i, config, seed_queue, record_queue);

    std::vector<std::jthread> worker_threads;
    worker_threads.reserve(workers.size());

    for (WorkerThread& thread : workers)
        worker_threads.emplace_back([worker = &thread](const std::stop_token& stop_token)
        {
            worker->Run(stop_token);
        });
    LOG_DEBUG(logger, "Worker threads started");

    CtrlC::Wait();
    LOG_INFO(logger, "Prepare to exit");

    for (std::jthread& worker_thread : worker_threads)
        worker_thread.request_stop();
    LOG_DEBUG(logger, "Worker thread be requested stop");

    for (std::jthread& worker_thread : worker_threads)
        worker_thread.join();
    LOG_INFO(logger, "Worker thread stopped");

    generator_thread.request_stop();
    recorder_thread.request_stop();
    LOG_INFO(logger, "Request other thread stopped");

    seed_queue.Close();
    record_queue.Close();
    LOG_INFO(logger, "Queue stopped");

    generator_thread.join();
    recorder_thread.join();

    return 0;
}
