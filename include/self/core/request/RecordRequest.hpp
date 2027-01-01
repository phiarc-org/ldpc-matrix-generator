// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/core/request/RecordRequest.hpp
// Header for RecordRequest.


#pragma once

#include <cstddef>
#include <cstdint>

struct RecordRequest {
    std::size_t matrix_index;
    std::uint64_t seed;
    double failure_rate_percent;
};
