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
| `Seed` | Random device | Base seed used for matrix generation. |

Producers wait when a bounded queue is full until a consumer removes an item.

### Storage

| Key | Default | Description |
| --- | --- | --- |
| `Threshold` | `0.01` | Storage threshold setting. |
| `Path` | `"out"` | Output directory. The program creates a file named with the current Unix timestamp inside it. |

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

The record thread writes every received record; `Threshold` is parsed but is not yet used to filter records.

### LDPC

| Key | Default | Description |
| --- | --- | --- |
| `Check` | `64` | Number of check nodes (parity-check matrix rows). |
| `Data` | `64` | Number of information bits. |
| `Weight` | `6.0` | Center parameter for the Gaussian row-weight distribution. |
| `Sigma` | `0.5` | Standard deviation for the Gaussian row-weight distribution. |
| `Alpha` | `0.8` | NMS normalization factor. |

The matrix width is calculated as `Check + Data`.

### Test

| Key | Default | Description |
| --- | --- | --- |
| `Seed` | Random device | Seed for test data and noise generation. |
| `Length` | `64` | Test data length. |
| `Sigma` | `0.5` | AWGN standard deviation and channel LLR scaling parameter. |
| `Max` | `16` | Maximum decoder iterations per codeword. |

## License

Copyright (c) 2026 PhiARC Inc. Licensed under the [Apache License 2.0](LICENSE).
