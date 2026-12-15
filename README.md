# LDPC Matrix Generator

An LDPC matrix generation and decoding performance testing tool. It generates sparse parity-check matrices, encodes test data, simulates transmission over a noisy channel, decodes the received signals, and records the result for each matrix.

## Features

- Generates sparse, lower-triangular parity-check matrices.
- Encodes test data and simulates BPSK transmission with additive Gaussian noise.
- Uses a normalized min-sum (NMS) decoder.
- Processes matrices concurrently with multiple workers.
- Uses blocking queues for seed and result requests.
- Writes records to a Unix-timestamp-named file under the configured output directory. Each line has the format `index value`.

## Build

Requirements: CMake 3.21 or later and a C++23-capable compiler. The project fetches spdlog, ctrlc, and toml++ with CMake FetchContent, so network access is required during the first configure.

```sh
cmake -S . -B build
cmake --build build --config Release
```

The executable is named `LdpcMatrixGenerator` (`LdpcMatrixGenerator.exe` on Windows).

## Run

The program reads `config.toml` from the current directory by default. Pass a configuration file path as the first argument to use another file:

```sh
./build/src/LdpcMatrixGenerator example/config.toml
```

Press `Ctrl+C` to request shutdown. Workers stop first; after the queues are closed, the record thread drains any queued records.

## Configuration

See [`example/config.toml`](example/config.toml) for a complete TOML configuration example.

### General

| Key | Default | Description |
| --- | --- | --- |
| `LogLevel` | `"info"` | Log level, such as `trace`, `debug`, `info`, `warn`, or `error`. |
| `Workers` | `8` | Number of worker threads. |
| `SeedQueueSize` | `size_t` maximum | Seed request queue capacity. If omitted, the queue is effectively unbounded. |
| `RecordQueueSize` | `size_t` maximum | Record request queue capacity. If omitted, the queue is effectively unbounded. |

Producers wait when a bounded queue is full until a consumer removes an item.

### Generation

| Key | Default | Description |
| --- | --- | --- |
| `MatrixSeed` | Random device | Base seed used to generate per-matrix seeds. |
| `CheckBitCount` | `64` | Number of check bits, which determines the parity-check matrix height. |
| `InformationBitCount` | `64` | Number of information bits. Matrix width is `CheckBitCount + InformationBitCount`. |
| `RowWeightCenter` | `6.0` | Center parameter for the Gaussian row-weight distribution. |
| `RowWeightStandardDeviation` | `0.5` | Standard deviation for the Gaussian row-weight distribution. |
| `Method` | `"lower_triangular_only_random"` | Matrix generation method. |

### Test

| Key | Default | Description |
| --- | --- | --- |
| `TestDataSeed` | Random device | Seed for test data and noise generation. |
| `DataBlockCount` | `1` | Number of information data blocks generated for each matrix test. |
| `ChannelNoiseSigma` | `0.5` | AWGN standard deviation and channel LLR scaling parameter. |
| `NmsNormalizationFactor` | `0.8` | Normalization factor used by the NMS decoder. |
| `MaxDecoderIterations` | `16` | Maximum decoder iterations per codeword. |
| `SameNoiseForParallelTests` | `false` | Reuse the same noise sample across parallel bit tests. |

### Storage

| Key | Default | Description |
| --- | --- | --- |
| `FailureRateThreshold` | `0.01` | Failure-rate threshold setting. It is parsed but not currently used to filter records. |
| `OutputPath` | `"out"` | Output directory. The program creates timestamp-named record files inside it. |

Record filenames use Unix timestamps with one-second precision. If multiple processes start in the same second and use the same storage path, their filenames can collide and their output may be overwritten or corrupted.

Each record file starts with six metadata lines:

```text
Version <version>
Seed <base-seed>
Height <check-bit-count>
Width <data-bit-count + check-bit-count>
Weight <row-weight-distribution-center>
Sigma <row-weight-distribution-standard-deviation>
```

Each remaining line contains a matrix index and its failure rate in percent, separated by a space:

```text
<matrix-index> <failure-rate-percent>
```

The binary data and seed files use fixed-width 8-byte entries addressed by `matrix_index * 8`. This byte offset must fit in a signed 64-bit stream position, limiting the index to at most `INT64_MAX / 8` (about `1.15e18`).

The record thread writes every received record; `FailureRateThreshold` is parsed but is not yet used to filter records.

## License

Copyright (c) 2026 PhiARC Inc. Licensed under the [Apache License 2.0](LICENSE).
