// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/tester/RecordRequest.hpp
// Header for RecordRequest.


#pragma once

#include <cstddef>
#include <mutex>

struct RecordRequest
{
    std::size_t index;
    double value;

    bool* completed;

    std::mutex* mutex;
    std::condition_variable* cv;
};
