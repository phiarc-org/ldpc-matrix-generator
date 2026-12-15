// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/common/Config.cpp
// Configure.


#include <random>
#include <limits>
#include <self/common/Config.hpp>

#include <toml++/toml.hpp>

Config::Config(const std::string_view& config_path)
{
    toml::table config = toml::parse_file(config_path);

    general.log_level = spdlog::level::from_str(config["General"]["LogLevel"].value_or("info"));
    general.workers = config["General"]["Workers"].value_or(8);
    general.seed_queue_size = config["General"]["SeedQueueSize"].value_or(std::numeric_limits<size_t>::max());
    general.record_queue_size = config["General"]["RecordQueueSize"].value_or(std::numeric_limits<size_t>::max());
    general.seed = config["General"]["Seed"].value_or(std::random_device{}());
    storage.threshold = config["Storage"]["Threshold"].value_or(0.01);
    storage.path = config["Storage"]["Path"].value_or(std::string{"out"});

    ldpc.check = config["LDPC"]["Check"].value_or(64);
    ldpc.data = config["LDPC"]["Data"].value_or(64);
    ldpc.weight = config["LDPC"]["Weight"].value_or(6.0);
    ldpc.sigma = config["LDPC"]["Sigma"].value_or(0.5);
    ldpc.alpha = config["LDPC"]["Alpha"].value_or(0.8);
    ldpc.generate_method = ParseGenerateMethodType(
        config["LDPC"]["GenerateMethod"].value_or("lower_triangular_only_random")
    );

    ldpc.height = ldpc.check;
    ldpc.width = ldpc.check + ldpc.data;

    test.seed = config["Test"]["Seed"].value_or(std::random_device{}());
    test.block = config["Test"]["Block"].value_or(1);
    test.length = test.block * ldpc.data;
    test.same_noise_for_parallel_tests = config["Test"]["SameNoiseForParallelTests"].value_or(false);
    test.noise_length = test.block * ldpc.width * (test.same_noise_for_parallel_tests ? 1 : 64);
    test.sigma = config["Test"]["Sigma"].value_or(0.5);
    test.max = config["Test"]["Max"].value_or(16);
}
