// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/thread/RecordThread.cpp
// Record thread.


#include <project.hpp>
#include <self/thread/RecordThread.hpp>

#include <chrono>

RecordThread::RecordThread(const Config& config, BlockingQueue<RecordRequest>& requests)
    : config_(config)
    , logger_("Record")
    , requests_(requests)
{
    std::filesystem::create_directories(config_.storage.path);

    const auto kUnixTimestamp = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
    const std::filesystem::path kRecordPath = config_.storage.path / std::to_string(kUnixTimestamp);
    record_file_.open(kRecordPath, std::ios::out);

    record_file_
        << "Version " << project::kVersion <<'\n'
        << "Seed " << config.general.seed << '\n'
        << "Height " << config.ldpc.height << '\n'
        << "Width " << config.ldpc.width << '\n';;
}

void RecordThread::Run()
{
    LOG_INFO(logger_, "Record Thread Started");

    RecordRequest request{};
    while (requests_.Pop(request))
    {
        LOG_TRACE(logger_, "Handle Record Request");

        record_file_ << request.matrix_index << ' ' << request.failure_rate_percent << '\n';
    }

    LOG_INFO(logger_, "Thread Stopped");
}
