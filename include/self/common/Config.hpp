// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/common/Config.hpp
// Header for configure.


#pragma once

#include <cstdint>
#include <expected>
#include <filesystem>
#include <string>
#include <string_view>
#include <spdlog/spdlog.h>

#include <self/method/GenerateMethodType.hpp>

struct Config
{
    struct General
    {
        spdlog::level::level_enum log_level;
        size_t workers;
        size_t seed_queue_size;
        size_t record_queue_size;
        size_t systemd_status_update_interval;
    };

    struct Generation
    {
        uint64_t matrix_seed;
        size_t check_bit_count;
        size_t information_bit_count;
        double row_weight_center;
        double row_weight_standard_deviation;
        GenerateMethodType method;

        size_t matrix_width;
        size_t matrix_height;
    };

    struct Test
    {
        uint64_t test_data_seed;
        size_t data_block_count;
        double channel_noise_sigma;
        double nms_normalization_factor;
        size_t max_decoder_iterations;
        bool same_noise_for_parallel_tests;

        size_t data_word_count;
        size_t noise_sample_count;
    };

    struct Storage
    {
        double failure_rate_threshold;
        std::filesystem::path output_path;
    };

    General general{};
    Generation generation{};
    Test test{};
    Storage storage{};

    static std::expected<Config, std::string> Load(std::string_view config_path);
    std::expected<void, std::string_view> Check() const;
};
