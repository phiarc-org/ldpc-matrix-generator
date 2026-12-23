// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/util/Statistics.hpp
// Header for statistical utilities.


#pragma once

#include <algorithm>
#include <cstddef>
#include <limits>
#include <ranges>
#include <tuple>
#include <type_traits>

namespace statistics
{
    template<typename Sequence>
        requires std::ranges::random_access_range<const Sequence>
            && std::ranges::sized_range<const Sequence>
            && std::is_arithmetic_v<std::ranges::range_value_t<const Sequence>>
    [[nodiscard]] double Percentile(const Sequence& sorted_sequence, const double percentile)
    {
        const size_t kSize = std::ranges::size(sorted_sequence);
        if (kSize == 0 || !(percentile >= 0 && percentile <= 100))
            return std::numeric_limits<double>::quiet_NaN();

        const double kIndex = percentile / 100 * static_cast<double>(kSize - 1);
        const auto kFirstIndex = static_cast<size_t>(kIndex);
        const size_t kSecondIndex = std::min(kFirstIndex + 1, kSize - 1);
        const double kFraction = kIndex - static_cast<double>(kFirstIndex);
        const auto kFirstValue = static_cast<double>(sorted_sequence[kFirstIndex]);
        const auto kSecondValue = static_cast<double>(sorted_sequence[kSecondIndex]);

        return kFirstValue + (kSecondValue - kFirstValue) * kFraction;
    }

    template<typename Sequence>
        requires std::ranges::input_range<const Sequence>
            && std::is_arithmetic_v<std::ranges::range_value_t<const Sequence>>
    [[nodiscard]] std::tuple<double, double, double> MeanAndVariance(const Sequence& sequence)
    {
        size_t count = 0;
        double mean = 0;
        double squared_deviation_sum = 0;

        for (const auto value : sequence)
        {
            count++;
            const auto kValue = static_cast<double>(value);
            const double kDelta = kValue - mean;
            mean += kDelta / static_cast<double>(count);
            const double kUpdatedDelta = kValue - mean;
            squared_deviation_sum += kDelta * kUpdatedDelta;
        }

        if (count == 0)
        {
            constexpr double kNotANumber = std::numeric_limits<double>::quiet_NaN();
            return {kNotANumber, kNotANumber, kNotANumber};
        }

        const double kPopulationVariance = squared_deviation_sum / static_cast<double>(count);
        const double kSampleVariance = count > 1
            ? squared_deviation_sum / static_cast<double>(count - 1)
            : std::numeric_limits<double>::quiet_NaN();

        return {mean, kPopulationVariance, kSampleVariance};
    }
}
