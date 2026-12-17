// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/command/HeaderParser.cpp
// Record header parser.


#include <self/command/HeaderParser.hpp>

#include <charconv>
#include <cstdint>
#include <utility>
#include <toml++/toml.hpp>

#include <project.hpp>

namespace header_parser
{
    std::expected<RecordHeader, std::string> Parse(const std::filesystem::path& header_path)
    {
        try
        {
            const toml::table header = toml::parse_file(header_path.string());

            const auto version = header["Version"].value<std::string>();
            if (!version)
                return std::unexpected(std::string("Version is missing or invalid."));
            const auto version_number = VersionNumber::Parse(version.value());
            if (!version_number)
                return std::unexpected(version_number.error());

            const auto seed_text = header["Seed"].value<std::string>();
            if (!seed_text)
                return std::unexpected(std::string("Seed is missing or invalid."));

            uint64_t seed{};
            const auto [seed_end, seed_error] = std::from_chars(
                seed_text->data(), seed_text->data() + seed_text->size(), seed
            );
            if (seed_error != std::errc{} || seed_end != seed_text->data() + seed_text->size())
                return std::unexpected(std::string("Seed is invalid."));

            const auto method_name = header["Method"].value<std::string>();
            if (!method_name)
                return std::unexpected(std::string("Method is missing or invalid."));
            const GenerateMethodType method = ParseGenerateMethodType(*method_name);
            if (method == GenerateMethodType::Unknown)
                return std::unexpected(std::string("Method does not name a supported generation method."));

            const auto height_value = header["Height"].value<int64_t>();
            if (!height_value || *height_value < 0 || !std::in_range<size_t>(*height_value))
                return std::unexpected(std::string("Height is missing or invalid."));

            const auto width_value = header["Width"].value<int64_t>();
            if (!width_value || *width_value < 0 || !std::in_range<size_t>(*width_value))
                return std::unexpected(std::string("Width is missing or invalid."));

            const auto weight = header["Weight"].value<double>();
            if (!weight)
                return std::unexpected(std::string("Weight is missing or invalid."));

            const auto sigma = header["Sigma"].value<double>();
            if (!sigma)
                return std::unexpected(std::string("Sigma is missing or invalid."));

            return RecordHeader{
                .version = version_number.value(),
                .seed = seed,
                .method = method,
                .height = static_cast<size_t>(height_value.value()),
                .width = static_cast<size_t>(width_value.value()),
                .weight = weight.value(),
                .sigma = sigma.value()
            };
        }
        catch (const toml::parse_error& error)
        {
            return std::unexpected(std::string(error.description()));
        }
    }

    std::expected<void, std::string> IsCompatibleVersion(const VersionNumber& in)
    {
        if (in < project::kCompatibleVersionNumber)
            return std::unexpected(std::format("Incompatible version: {}, least version {}", in, project::kCompatibleVersion));
        return {};
    }
}
