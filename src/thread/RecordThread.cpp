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
#include <cstdint>
#include <string>
#include <ctrlc/Notify.hpp>
#include <spdlog/spdlog.h>

RecordThread::RecordThread(const Config& config, BlockingQueue<RecordRequest>& requests, bool& is_failed)
    : config_(config)
    , logger_("Record")
    , requests_(requests)
    , last_index_(0)
{
    std::filesystem::create_directories(config_.storage.output_path);

    const auto kUnixTimestamp = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();

    const std::filesystem::path kRecordDataPath = config_.storage.output_path / (std::to_string(kUnixTimestamp) + ".lmg.data");
    record_data_file_.open(kRecordDataPath, std::ios::binary);
    if (!record_data_file_.is_open())
    {
        LOG_ERROR(logger_, "Could not open the ofstream {}", kRecordDataPath.string());
        is_failed = true;
        return;
    }

    const std::filesystem::path kRecordSeedPath = config_.storage.output_path / (std::to_string(kUnixTimestamp) + ".lmg.seed");
    record_seed_file_.open(kRecordSeedPath, std::ios::binary);
    if (!record_seed_file_.is_open())
    {
        LOG_ERROR(logger_, "Could not open the ofstream {}", kRecordSeedPath.string());
        is_failed = true;
        return;
    }

    {
        const std::filesystem::path kRecordHeaderPath = config_.storage.output_path / (std::to_string(kUnixTimestamp) + ".lmg.toml");
        std::ofstream record_header_file;
        record_header_file.open(kRecordHeaderPath);
        if (!record_header_file.is_open())
        {
            LOG_ERROR(logger_, "Could not open the ofstream {}", kRecordHeaderPath.string());
            is_failed = true;
            return;
        }
        record_header_file << RecordHeader(config).ToTomlTable();
    }
}

void RecordThread::Run()
{
    LOG_INFO(logger_, "Record Thread Started");

    RecordRequest request{};
    while (requests_.Pop(request))
    {
        LOG_TRACE(logger_, "Handle Record Request");

        if (request.matrix_index + 1 > last_index_)
        {
            const size_t kDiff = request.matrix_index - last_index_;
            last_index_ = request.matrix_index + 1;

            record_data_file_.seekp(0, std::ios::end);
            record_seed_file_.seekp(0, std::ios::end);

            for (size_t i = 0; i < kDiff; i++)
            {
                record_data_file_.write(
                    reinterpret_cast<const char*>(&kEmptyFailureRate),
                    sizeof(kEmptyFailureRate)
                );
                record_seed_file_.write(
                    reinterpret_cast<const char*>(&kEmptySeed),
                    sizeof(kEmptySeed)
                );
            }
        } else
        {
            const size_t kDataIndex = request.matrix_index * sizeof(double);
            record_data_file_.seekp(std::in_range<int64_t>(kDataIndex) ? static_cast<int64_t>(kDataIndex) : 0);

            const size_t kSeedIndex = request.matrix_index * sizeof(uint64_t);
            record_seed_file_.seekp(std::in_range<int64_t>(kSeedIndex) ? static_cast<int64_t>(kSeedIndex) : 0);
        }

        record_data_file_.write(reinterpret_cast<const char*>(&request.failure_rate_percent), sizeof(double));
        record_seed_file_.write(reinterpret_cast<const char*>(&request.seed), sizeof(uint64_t));

        if (request.matrix_index > notified_index_ && request.matrix_index % config_.general.systemd_status_update_interval == 0)
        {
            notified_index_ = request.matrix_index;
            Notify::Status(std::format("Finished: {}", notified_index_));
        }
    }

    LOG_INFO(logger_, "Thread Stopped");
}

RecordHeader::RecordHeader(const Config& config)
    : version(project::kVersion)
    , seed(config.generation.matrix_seed)
    , method(config.generation.method)
    , height(config.generation.matrix_height)
    , width(config.generation.matrix_width)
    , weight(config.generation.row_weight_center)
    , sigma(config.generation.row_weight_standard_deviation)
{}

toml::table RecordHeader::ToTomlTable() const
{
    toml::table table;
    table.insert("Version", std::string(version));
    table.insert("Seed", std::to_string(seed));
    switch (method)
    {
        case GenerateMethodType::LowerTriangularOnlyRandom:
            table.insert("Method", "lower_triangular_only_random");
            break;
        case GenerateMethodType::Unknown:
            table.insert("Method", "unknown");
            break;
    }
    table.insert("Height", static_cast<std::int64_t>(height));
    table.insert("Width", static_cast<std::int64_t>(width));
    table.insert("Weight", weight);
    table.insert("Sigma", sigma);
    return table;
}
