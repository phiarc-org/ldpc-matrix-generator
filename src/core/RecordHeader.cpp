// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/core/RecordHeader.cpp
// Record metadata.


#include <project.hpp>
#include <self/core/RecordHeader.hpp>

#include <format>

#include <self/common/Config.hpp>

RecordHeader RecordHeader::FromConfig(const Config& config)
{
    return {
        .version = project::kVersionNumber,
        .seed = config.generation.matrix_seed,
        .method = config.generation.method,
        .height = config.generation.matrix_height,
        .width = config.generation.matrix_width,
        .weight = config.generation.row_weight_center,
        .sigma = config.generation.row_weight_standard_deviation
    };
}

toml::table RecordHeader::ToTomlTable() const
{
    toml::table table;
    table.insert("Version", std::format("{}", version));
    table.insert("Seed", std::to_string(seed));
    switch (method)
    {
        case GenerateMethodType::LowerTriangularOnlyRandom:
            table.insert("Method", "lower_triangular_only_random");
            break;
        case GenerateMethodType::Unknown:
            table.insert("Method", "unknown");
            break;
    }
    table.insert("Height", static_cast<std::int64_t>(height));
    table.insert("Width", static_cast<std::int64_t>(width));
    table.insert("Weight", weight);
    table.insert("Sigma", sigma);
    return table;
}
