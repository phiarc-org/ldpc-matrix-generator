// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /tests/unit/DecoderTest.cpp
// Tests for Decoder.

#include <gtest/gtest.h>

#include <self/core/Decoder.hpp>

TEST(DecoderTest, DecodesNoiselessSignal) {
    SparseMatrix matrix(4, 2);
    matrix.adjacency_list.neighbors = {0, 2, 1, 3};
    matrix.adjacency_list.offsets = {0, 2, 4};

    std::vector<double> signal = {-1.0, 1.0, -1.0, 1.0};

    LdpcDecoder decoder(matrix, 0.5, 0.8);
    decoder.LoadSignal(signal);

    EXPECT_TRUE(decoder.Decode(16));
    EXPECT_EQ(decoder.GetDecodedBits(),
              (std::vector<bool>{true, false, true, false}));
}

TEST(DecoderTest, DecodesNoisySignal) {
    SparseMatrix matrix(4, 2);
    matrix.adjacency_list.neighbors = {0, 2, 1, 3};
    matrix.adjacency_list.offsets = {0, 2, 4};

    std::vector<double> signal = {0.1, 1.1, -0.7, 0.8};

    LdpcDecoder decoder(matrix, 1.0, 0.8);
    decoder.LoadSignal(signal);

    EXPECT_FALSE(decoder.SatisfiesParityChecks());

    EXPECT_TRUE(decoder.Decode(16));
    EXPECT_TRUE(decoder.SatisfiesParityChecks());
    EXPECT_EQ(decoder.GetDecodedBits(),
              (std::vector<bool>{true, false, true, false}));
}

TEST(DecoderTest, DecodesDifferentCodewords) {
    SparseMatrix matrix(4, 2);
    matrix.adjacency_list.neighbors = {0, 2, 1, 3};
    matrix.adjacency_list.offsets = {0, 2, 4};

    const std::vector<std::vector<double>> kSignals = {
        {1.0, 1.0, 1.0, 1.0},
        {1.0, -1.0, 1.0, -1.0},
        {-1.0, -1.0, -1.0, -1.0},
    };

    const std::vector<std::vector<bool>> kExpectedBits = {
        {false, false, false, false},
        {false, true, false, true},
        {true, true, true, true},
    };
    for (size_t i = 0; i < kSignals.size(); i++) {
        std::vector<double> signal = kSignals[i];
        LdpcDecoder decoder(matrix, 0.5, 0.8);
        decoder.LoadSignal(signal);

        EXPECT_TRUE(decoder.Decode(16));
        EXPECT_EQ(decoder.GetDecodedBits(), kExpectedBits[i]);
    }
}

TEST(DecoderTest, AcceptsSatisfiedParityChecks) {
    SparseMatrix matrix(4, 2);
    matrix.adjacency_list.neighbors = {0, 2, 1, 3};
    matrix.adjacency_list.offsets = {0, 2, 4};

    std::vector<double> signal = {1.0, -1.0, 1.0, -1.0};

    LdpcDecoder decoder(matrix, 0.5, 0.8);
    decoder.LoadSignal(signal);

    EXPECT_TRUE(decoder.SatisfiesParityChecks());
}

TEST(DecoderTest, ConvergesWithinOneIteration) {
    SparseMatrix matrix(4, 2);
    matrix.adjacency_list.neighbors = {0, 2, 1, 3};
    matrix.adjacency_list.offsets = {0, 2, 4};

    std::vector<double> signal = {0.1, 1.1, -0.7, 0.8};

    LdpcDecoder decoder(matrix, 1.0, 0.8);
    decoder.LoadSignal(signal);

    EXPECT_FALSE(decoder.SatisfiesParityChecks());

    EXPECT_TRUE(decoder.Decode(1));
    EXPECT_EQ(decoder.GetDecodedBits(),
              (std::vector<bool>{true, false, true, false}));
}
