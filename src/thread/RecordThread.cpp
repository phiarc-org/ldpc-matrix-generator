// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/thread/RecordThread.cpp
// Record thread.


#include <self/thread/RecordThread.hpp>
#include <project.hpp>

#include <chrono>

RecordThread::RecordThread(const Config& config, BlockingQueue<RecordRequest>& requests)
    : config_(config)
    , logger_("Record")
    , requests_(requests)
{
    std::filesystem::create_directories(config_.storage.path);

    const auto unix_timestamp = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
    const std::filesystem::path record_path = config_.storage.path / std::to_string(unix_timestamp);
    record_file_.open(record_path, std::ios::out);

    record_file_
        << "Version " << project::kVersion <<'\n'
        << "Seed " << config.general.seed << '\n';
}

void RecordThread::Run()
{
    LOG_INFO(logger_, "Record Thread Started");

    RecordRequest request{};
    while (requests_.Pop(request))
    {
        LOG_TRACE(logger_, "Handle Record Request");

        record_file_ << request.index << ' ' << request.value << '\n';
    }

    LOG_INFO(logger_, "Thread Stopped");
}
