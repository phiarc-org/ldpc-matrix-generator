// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/thread/RecordThread.cpp
// Record thread.


#include <self/thread/RecordThread.hpp>

#include <chrono>

RecordThread::RecordThread(const Config& config, BlockingQueue<RecordRequest>& requests)
    : config_(config)
    , requests_(requests)
    , logger_("Record")
{
    std::filesystem::create_directories(config_.storage.path);

    const auto unix_timestamp = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
    const std::filesystem::path record_path = config_.storage.path / std::to_string(unix_timestamp);
    record_file_.open(record_path, std::ios::out);
}

void RecordThread::Run()
{
    LOG_INFO(logger_, "Record Thread Started");

    RecordRequest request{};
    while (requests_.Pop(request))
    {
        LOG_TRACE(logger_, "Handle Record Request");

        // TODO

        *request.completed = true;

        request.cv->notify_all();
    }

    LOG_INFO(logger_, "Thread Stopped");
}
