// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/core/request/SeedRequest.hpp
// Header for SeedRequest.


#pragma once

#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <mutex>

struct SeedRequest
{
    std::uint64_t* seed;
    std::size_t* index;

    bool* completed;

    std::mutex* mutex;
    std::condition_variable_any* cv;
};
