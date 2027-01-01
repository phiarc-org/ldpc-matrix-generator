// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/util/AdjacencyList.hpp
// Header for adjacency list.


#pragma once

#include <cstddef>
#include <vector>

struct AdjacencyList {
    std::vector<size_t> offsets;
    std::vector<size_t> neighbors;
};
