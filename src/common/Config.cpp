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

    generation.matrix_seed = config["Generation"]["MatrixSeed"].value_or(std::random_device{}());
    generation.check_bit_count = config["Generation"]["CheckBitCount"].value_or(64);
    generation.information_bit_count = config["Generation"]["InformationBitCount"].value_or(64);
    generation.row_weight_center = config["Generation"]["RowWeightCenter"].value_or(6.0);
    generation.row_weight_standard_deviation = config["Generation"]["RowWeightStandardDeviation"].value_or(0.5);
    generation.method = ParseGenerateMethodType(
        config["Generation"]["Method"].value_or("lower_triangular_only_random")
    );
    generation.matrix_height = generation.check_bit_count;
    generation.matrix_width = generation.check_bit_count + generation.information_bit_count;

    test.test_data_seed = config["Test"]["TestDataSeed"].value_or(std::random_device{}());
    test.data_block_count = config["Test"]["DataBlockCount"].value_or(1);
    test.channel_noise_sigma = config["Test"]["ChannelNoiseSigma"].value_or(0.5);
    test.nms_normalization_factor = config["Test"]["NmsNormalizationFactor"].value_or(0.8);
    test.max_decoder_iterations = config["Test"]["MaxDecoderIterations"].value_or(16);
    test.same_noise_for_parallel_tests = config["Test"]["SameNoiseForParallelTests"].value_or(false);
    test.data_word_count = test.data_block_count * generation.information_bit_count;
    test.noise_sample_count = test.data_block_count * generation.matrix_width
        * (test.same_noise_for_parallel_tests ? 1 : 64);

    storage.failure_rate_threshold = config["Storage"]["FailureRateThreshold"].value_or(0.01);
    storage.output_path = config["Storage"]["OutputPath"].value_or(std::string{"out"});
}
