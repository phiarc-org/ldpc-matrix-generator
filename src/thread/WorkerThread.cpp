// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /src/thread/WorkerThread.cpp
// Thread for worker.


#include <self/thread/WorkerThread.hpp>

#include <iostream>
#include <random>

#include <self/core/Decoder.hpp>
#include <self/core/TestData.hpp>
#include <self/core/encode/Encoder.hpp>
#include <self/method/methods/LowerTriangularOnlyRandom.hpp>

WorkerThread::WorkerThread(const size_t& number, const Config& config,
                           const GenerateMethod& method,
                           BlockingQueue<SeedRequest>& seeds,
                           BlockingQueue<RecordRequest>& recorder)
    : logger_(std::format("Worker {}", number)),
      config_(config),
      method_(method),
      matrix_(config_.generation.matrix_width,
              config_.generation.matrix_height),
      seeds_(seeds),
      recorder_(recorder) {}

void WorkerThread::Run(const std::stop_token& st) {
    std::condition_variable_any cv;
    size_t matrix_index = 0;

    LOG_DEBUG(logger_, "Started");

    while (!st.stop_requested()) {
        uint64_t seed{};
        std::mutex mutex;
        bool completed{false};
        const SeedRequest seed_request(&seed, &matrix_index, &completed, &mutex,
                                       &cv);
        std::unique_lock lock(mutex);
        seeds_.Push(seed_request);
        LOG_TRACE(logger_, "Push request");

        cv.wait(lock, [&completed] { return completed; });
        LOG_TRACE(logger_, "Complete request {}", seed);
        std::mt19937_64 rng(seed);

        generate_method::Generate(method_, matrix_, rng);
        LOG_TRACE(logger_, "Generate matrix \n{}", matrix_);

        LdpcEncoder encoder(
            matrix_, encode_method::Get(generate_method::GetType(method_)));
        LOG_TRACE(logger_, "Initialize the encoder");
        std::vector<uint64_t>& code = encoder.GetCode();

        LdpcDecoder decoder(matrix_, config_.test.channel_noise_sigma,
                            config_.test.nms_normalization_factor);
        LOG_TRACE(logger_, "Initialize the decoder");

        size_t data_index = 0;
        size_t noise_index = 0;
        std::array<std::vector<double>, 64> signal;

        for (std::vector<double>& data : signal) data.resize(matrix_.width);

        size_t false_count{0};

        while (data_index < test_data::data.size()) {
            code.resize(matrix_.width - matrix_.height);
            code.reserve(matrix_.width);

            for (size_t i = 0; i < matrix_.width - matrix_.height; i++) {
                code[i] = test_data::data[data_index];
                data_index++;
            }

            encoder.Encode();

            for (size_t i = 0; i < matrix_.width; i++) {
                for (size_t j = 0; j < 64; j++)
                    signal[j][i] =
                        (code[i] & (static_cast<uint64_t>(1) << j) ? -1.0
                                                                   : 1.0) +
                        test_data::noise[config_.test
                                                 .same_noise_for_parallel_tests
                                             ? noise_index
                                             : noise_index * 64 + j];
                noise_index++;
            }

            for (size_t i = 0; i < 64; i++) {
                decoder.LoadSignal(signal[i]);
                decoder.Decode(config_.test.max_decoder_iterations);
                std::vector<bool> decoded = decoder.GetDecodedBits();

                bool result = true;
                for (size_t j = 0; j < code.size(); j++) {
                    bool source = code[j] & (static_cast<uint64_t>(1) << i);
                    result = decoded[j] ^ source;
                    if (result) {
                        false_count++;
                        break;
                    }
                }
            }

            code.clear();
        }

        double failure_rate_percent =
            static_cast<double>(false_count) * count_frac_;

        const RecordRequest record_request(matrix_index, seed,
                                           failure_rate_percent);
        recorder_.Push(record_request);
        LOG_DEBUG(logger_, "Failed {:06.2f}%", failure_rate_percent);

        matrix_.adjacency_list.neighbors.clear();
        matrix_.adjacency_list.offsets.clear();
    }

    LOG_INFO(logger_, "Stopped");
}
