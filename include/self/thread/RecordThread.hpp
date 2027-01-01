// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/thread/RecordThread.hpp
// Header for record thread.


#pragma once

#include <fstream>

#include <self/common/Config.hpp>
#include <self/common/Logger.hpp>
#include <self/core/request/RecordRequest.hpp>
#include <self/util/Queue.hpp>

class RecordThread {
   public:
    RecordThread(const Config& config, BlockingQueue<RecordRequest>& requests,
                 bool& is_failed);

    void Run();

   private:
    const Config& config_;
    ThreadLogger logger_;

    BlockingQueue<RecordRequest>& requests_;

    std::ofstream record_data_file_;
    std::ofstream record_seed_file_;

    size_t last_index_;

    size_t notified_index_ = 0;

    static constexpr double kEmptyFailureRate{};
    static constexpr uint64_t kEmptySeed{};
};
