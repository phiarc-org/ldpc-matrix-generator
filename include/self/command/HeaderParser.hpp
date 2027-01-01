// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/command/HeaderParser.hpp
// Header for record header parser.


#pragma once

#include <expected>
#include <filesystem>
#include <string>

#include <self/core/RecordHeader.hpp>

namespace header_parser {
std::expected<RecordHeader, std::string> Parse(
    const std::filesystem::path& header_path);
std::expected<void, std::string> IsCompatibleVersion(const VersionNumber& in);
}  // namespace header_parser
