// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/thread/RecordThread.hpp
// Header for record thread.


#pragma once

#include <fstream>

#include <self/conf/Config.hpp>
#include <self/log/Logger.hpp>
#include <self/tester/RecordRequest.hpp>
#include <self/util/Queue.hpp>

class RecordThread
{
public:
    RecordThread(const Config& config, BlockingQueue<RecordRequest>& requests);

    void Run(const std::stop_token& stop_token);

private:
    const Config& config_;
    ThreadLogger logger_;

    BlockingQueue<RecordRequest>& requests_;
    std::ofstream record_file_;
};
