// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/thread/WorkerThread.hpp
// Header for worker thread.


#pragma once

#include <self/common/Config.hpp>
#include <self/common/Logger.hpp>
#include <self/core/TestData.hpp>
#include <self/core/request/RecordRequest.hpp>
#include <self/core/request/SeedRequest.hpp>
#include <self/matrix/Matrix.hpp>
#include <self/method/GenerateMethod.hpp>
#include <self/util/GaussianGenerator.hpp>
#include <self/util/Queue.hpp>

class WorkerThread {
   public:
    WorkerThread(const size_t& number, const Config& config,
                 const GenerateMethod& method,
                 BlockingQueue<SeedRequest>& seeds,
                 BlockingQueue<RecordRequest>& recorder);

    void Run(const std::stop_token& st);

   private:
    ThreadLogger logger_;

    const Config& config_;
    const GenerateMethod& method_;

    SparseMatrix matrix_;

    BlockingQueue<SeedRequest>& seeds_;
    BlockingQueue<RecordRequest>& recorder_;

    double count_frac_ = static_cast<double>(matrix_.width - matrix_.height) /
                         static_cast<double>(64 * test_data::data.size()) * 100;
};
