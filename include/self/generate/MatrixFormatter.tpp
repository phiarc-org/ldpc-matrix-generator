// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/generate/MatrixFormatter.tpp
// Formatter for Matrix.


#pragma once

#include <format>

template <>
struct std::formatter<Matrix> : std::formatter<std::string>
{
    static constexpr auto parse(const std::format_parse_context& ctx) {
        return ctx.begin();
    }

    static constexpr auto format(const Matrix& matrix, std::format_context& ctx)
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

    static constexpr auto format(const SparseMatrix& matrix_in, std::format_context& ctx)
    {
        const Matrix kMatrix = ToMatrix(matrix_in);
        return std::formatter<Matrix>::format(kMatrix, ctx);
    }
};
