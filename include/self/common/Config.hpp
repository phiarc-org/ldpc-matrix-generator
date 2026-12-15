// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/common/Config.hpp
// Header for configure.


#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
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
        uint64_t seed;
        uint64_t data_seed;
    };

    struct Storage
    {
        double threshold;
        std::filesystem::path path;
    };

    struct Ldpc
    {
        size_t check;
        size_t data;
        double weight;
        double sigma;
        double alpha;
        GenerateMethodType generate_method;

        size_t width;
        size_t height;
    };

    struct Test
    {
        uint64_t seed;
        size_t block;
        size_t length;
        size_t noise_length;
        double sigma;
        size_t max;
        bool same_noise_for_parallel_tests;
    };

    General general{};
    Storage storage{};
    Ldpc ldpc{};
    Test test{};

    explicit Config(const std::string_view& log_path);
};
