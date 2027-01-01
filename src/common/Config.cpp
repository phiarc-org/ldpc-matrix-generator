// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /src/common/Config.cpp
// Configure.


#include <self/common/Config.hpp>

#include <cmath>
#include <limits>
#include <random>
#include <string>
#include <toml++/toml.hpp>

std::expected<Config, std::string_view> Config::Load(
    const std::string_view config_path) {
    try {
        toml::table config = toml::parse_file(config_path);
        Config result{};

        result.general.log_level = spdlog::level::from_str(
            config["General"]["LogLevel"].value_or("info"));
        result.general.workers = config["General"]["Workers"].value_or(8);
        result.general.seed_queue_size =
            config["General"]["SeedQueueSize"].value_or(
                std::numeric_limits<size_t>::max());
        result.general.record_queue_size =
            config["General"]["RecordQueueSize"].value_or(
                std::numeric_limits<size_t>::max());
        result.general.systemd_status_update_interval =
            config["General"]["SystemdStatusUpdateInterval"].value_or(1);

        result.generation.matrix_seed =
            config["Generation"]["MatrixSeed"].value_or(std::random_device{}());

        if (const auto kCheckBitCount =
                config["Generation"]["CheckBitCount"].value<size_t>())
            result.generation.check_bit_count = kCheckBitCount.value();
        else
            return std::unexpected(
                "CheckBitCount must exist and be of type size_t");

        if (const auto kInformationBitCount =
                config["Generation"]["InformationBitCount"].value<size_t>())
            result.generation.information_bit_count =
                kInformationBitCount.value();
        else
            return std::unexpected(
                "InformationBitCount must exist and be of type size_t");

        if (const auto kRowWeightCenter =
                config["Generation"]["RowWeightCenter"].value<double>())
            result.generation.row_weight_center = kRowWeightCenter.value();
        else
            return std::unexpected(
                "RowWeightCenter must exist and be of type double");

        result.generation.row_weight_standard_deviation =
            config["Generation"]["RowWeightStandardDeviation"].value_or(0.5);

        if (const auto kMethod =
                config["Generation"]["Method"].value<std::string>())
            result.generation.method = ParseGenerateMethodType(kMethod.value());
        else
            return std::unexpected("Method must exist");

        result.generation.matrix_height = result.generation.check_bit_count;
        result.generation.matrix_width =
            result.generation.check_bit_count +
            result.generation.information_bit_count;

        result.test.test_data_seed =
            config["Test"]["TestDataSeed"].value_or(std::random_device{}());
        result.test.data_block_count =
            config["Test"]["DataBlockCount"].value_or(1);
        result.test.channel_noise_sigma =
            config["Test"]["ChannelNoiseSigma"].value_or(0.5);
        result.test.nms_normalization_factor =
            config["Test"]["NmsNormalizationFactor"].value_or(0.8);
        result.test.max_decoder_iterations =
            config["Test"]["MaxDecoderIterations"].value_or(16);
        result.test.same_noise_for_parallel_tests =
            config["Test"]["SameNoiseForParallelTests"].value_or(false);
        result.test.data_word_count = result.test.data_block_count *
                                      result.generation.information_bit_count;
        result.test.noise_sample_count =
            result.test.data_block_count * result.generation.matrix_width *
            (result.test.same_noise_for_parallel_tests ? 1 : 64);

        result.storage.failure_rate_threshold =
            config["Storage"]["FailureRateThreshold"].value_or(0.01);
        result.storage.output_path =
            config["Storage"]["OutputPath"].value_or(std::string{"out"});

        if (std::expected<void, std::string_view> result_check = result.Check();
            !result_check)
            return std::unexpected(result_check.error());

        return result;
    } catch (const toml::parse_error& error) {
        return std::unexpected(error.description());
    }
}

std::expected<void, std::string_view> Config::Check() const {
    if (general.workers == 0)
        return std::unexpected("Workers must be greater than zero.");
    if (general.seed_queue_size == 0)
        return std::unexpected("SeedQueueSize must be greater than zero.");
    if (general.record_queue_size == 0)
        return std::unexpected("RecordQueueSize must be greater than zero.");
    if (generation.check_bit_count == 0)
        return std::unexpected("CheckBitCount must be greater than zero.");
    if (generation.information_bit_count == 0)
        return std::unexpected(
            "InformationBitCount must be greater than zero.");
    if (generation.check_bit_count >
        std::numeric_limits<size_t>::max() - generation.information_bit_count)
        return std::unexpected(
            "CheckBitCount plus InformationBitCount exceeds the "
            "supported range.");
    if (generation.method == GenerateMethodType::Unknown)
        return std::unexpected(
            "Method does not name a supported generation method.");
    if (!std::isfinite(generation.row_weight_center) ||
        generation.row_weight_center < 0 ||
        generation.row_weight_center >
            static_cast<double>(generation.matrix_width))
        return std::unexpected(
            "RowWeightCenter must be finite and between zero and "
            "the matrix width.");
    if (!std::isfinite(generation.row_weight_standard_deviation) ||
        generation.row_weight_standard_deviation <= 0)
        return std::unexpected(
            "RowWeightStandardDeviation must be finite and greater "
            "than zero.");
    if (general.systemd_status_update_interval <= 0)
        return std::unexpected(
            "SystemdStatusUpdateInterval must be greater than zero.");

    if (test.data_block_count == 0)
        return std::unexpected("DataBlockCount must be greater than zero.");
    if (!std::isfinite(test.channel_noise_sigma) ||
        test.channel_noise_sigma <= 0)
        return std::unexpected(
            "ChannelNoiseSigma must be finite and greater than zero.");
    if (!std::isfinite(test.nms_normalization_factor) ||
        test.nms_normalization_factor <= 0 || test.nms_normalization_factor > 1)
        return std::unexpected(
            ("NmsNormalizationFactor must be greater than zero and "
             "at most one."));
    if (test.max_decoder_iterations == 0)
        return std::unexpected(
            "MaxDecoderIterations must be greater than zero.");
    if (test.data_block_count >
        std::numeric_limits<size_t>::max() / generation.information_bit_count)
        return std::unexpected(
            "DataBlockCount is too large for InformationBitCount.");
    if (test.data_block_count >
        std::numeric_limits<size_t>::max() / generation.matrix_width)
        return std::unexpected(
            "DataBlockCount is too large for the matrix width.");
    if (!test.same_noise_for_parallel_tests &&
        test.data_block_count * generation.matrix_width >
            std::numeric_limits<size_t>::max() / 64)
        return std::unexpected(
            "DataBlockCount is too large for the parallel noise samples.");

    if (!std::isfinite(storage.failure_rate_threshold) ||
        storage.failure_rate_threshold < 0 ||
        storage.failure_rate_threshold > 100)
        return std::unexpected(
            "FailureRateThreshold must be finite and between zero and 100.");
    if (storage.output_path.empty())
        return std::unexpected(("OutputPath must not be empty."));

    return {};
}
