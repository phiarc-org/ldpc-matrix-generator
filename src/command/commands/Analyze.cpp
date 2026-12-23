// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/command/commands/Analyze.cpp
// Analyze command.


#include <self/command/commands/Analyze.hpp>

#include <fstream>
#include <iostream>

#include <self/command/HeaderParser.hpp>
#include <self/core/RecordHeader.hpp>
#include <self/util/Statistics.hpp>

namespace commands::analyze
{
    void Register(CLI::App& app, Arguments& arguments)
    {
        auto* command = app.add_subcommand(
            "analyze",
            "Analyze the statistics information."
        );

        command->add_option(
            "path",
            arguments.path,
            "Path to the output file ( without last file extension )"
        )->required();
    }

    bool WasParsed(const CLI::App& app)
    {
        return app.get_subcommand("analyze")->parsed();
    }

    void Run(const Arguments& arguments)
    {
        const std::string kHeaderPath = arguments.path + ".toml";

        std::expected<RecordHeader, std::string> header_result = header_parser::Parse(kHeaderPath);
        if (!header_result)
        {
            std::cerr << "Error parsing toml header: " << header_result.error() << std::endl;
            return;
        }
        RecordHeader header = header_result.value();

        if (std::expected<void, std::string> result = header_parser::IsCompatibleVersion(header.version); !result)
        {
            std::cerr << result.error() << std::endl;
            return;
        }

        std::vector<double> datas;

        {
            const std::string kDataPath = arguments.path + ".data";
            std::ifstream data_file(kDataPath, std::ios::binary);
            if (!data_file.is_open())
            {
                std::cerr << kDataPath << " open failed\n";
                return;
            }

            data_file.seekg(0, std::ios::end);
            if (const std::streamsize file_size = data_file.tellg(); file_size == std::streampos(-1))
                std::cerr << kDataPath << "Failed to get file size\n";
            else
                datas.reserve(file_size / sizeof(double));
            data_file.seekg(0);

            double value;
            while (data_file.read(reinterpret_cast<char*>(&value), sizeof(double)))
                datas.push_back(value);
        }

        std::ranges::sort(datas);

        std::cout << "Size: " << datas.size() << " elements\n";

        for (double location : kPercentLocation)
            std::cout << "P" << location << ": " << statistics::Percentile(datas, location) << std::endl;

        const auto [kMean, kPopulationVariance, kSampleVariance] = statistics::MeanAndVariance(datas);

        std::cout << std::format(
            "Mean: {}\n"
            "Population Variance: {}\n"
            "Sample Variance: {}\n",
            kMean, kPopulationVariance, kSampleVariance
        );
    }
}
