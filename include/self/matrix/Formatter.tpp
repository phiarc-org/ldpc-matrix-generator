// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/matrix/Formatter.tpp
// Formatter for Matrix.


#pragma once

#include <format>

template <>
struct std::formatter<DenseMatrix> : std::formatter<std::string>
{
    static constexpr auto parse(const std::format_parse_context& ctx) {
        return ctx.begin();
    }

    static constexpr auto format(const DenseMatrix& matrix, std::format_context& ctx)
    {
        auto out = ctx.out();
        for (size_t row = 0; row < matrix.height; row++)
        {
            for (size_t col = 0; col < matrix.width; col++)
                *out++ = matrix.Get(row, col) ? 'X' : 'O';
            *out++ = '\n';
        }

        return out;
    }
};

template <>
struct std::formatter<SparseMatrix> : std::formatter<std::string>
{
    static constexpr auto parse(const std::format_parse_context& ctx) {
        return ctx.begin();
    }

    // TODO(C3615): The MSVC toolchain provided by GitLab Windows Runners has incomplete C++23 support.
    // The build fails on GitLab Windows Runners, while succeeding on GitHub Actions and local environments.
    //static constexpr auto format(const SparseMatrix& matrix_in, std::format_context& ctx)
    static auto format(const SparseMatrix& matrix_in, std::format_context& ctx)
    {
        const DenseMatrix kMatrix = ToDenseMatrix(matrix_in);
        return std::formatter<DenseMatrix>::format(kMatrix, ctx);
    }
};
