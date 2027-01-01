// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/core/request/SeedRequest.hpp
// Header for SeedRequest.


#pragma once

#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <mutex>

struct SeedRequest {
    std::uint64_t* seed_output;
    std::size_t* matrix_index_output;

    bool* is_completed;

    std::mutex* completion_mutex;
    std::condition_variable_any* completion_cv;
};
