# LDPC Matrix Generator

LDPC Matrix Generator is a C++23 research tool for generating sparse Low-Density Parity-Check (LDPC) matrices and evaluating their decoding performance over simulated communication channels.

It currently implements the `lower_triangular_only_random` construction method, combining a multi-threaded evaluation engine with a standalone CLI utility for inspecting experiment records, computing statistics, reconstructing matrices, and exporting sparse matrix data.

## Features

- Generates sparse parity-check matrices using a randomized lower-triangular construction with Gaussian-distributed row weights.
- Encodes pre-generated test blocks and simulates BPSK transmission over an additive white Gaussian noise (AWGN) channel.
- Evaluates channel output with a normalized min-sum (NMS) decoder.
- Runs matrix generation and decoding concurrently across configurable worker threads.
- Records per-matrix failure rates, individual matrix seeds, and generation metadata.
- Provides CLI subcommands to inspect headers, list results, compute summary statistics, replay matrices, and export non-zero locations.
- Supports Linux `systemd` readiness and progress notifications.

## Components

Building the project produces two executables:

| Executable | Purpose |
| --- | --- |
| `LdpcMatrixGenerator` | Generates matrices, runs channel/decoder simulations, and writes experiment records. |
| `LdpcMatrixCommand` | Reads experiment records and provides `head`, `list`, `analyze`, `replay`, and `export` subcommands. |

## Requirements

- CMake 3.21 or later.
- A C compiler and a C++ compiler with C++23 support.
- Git and network access during the first CMake configuration (dependencies `spdlog`, `ctrlc`, `toml++`, `CLI11`, and `GoogleTest` are fetched via `FetchContent`).
- **Linux only:** systemd development headers for the notification component (on Debian/Ubuntu: `sudo apt-get install libsystemd-dev`).

## Build and test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
```

Run the unit tests with:

```sh
ctest --test-dir build -C Release --output-on-failure
```

Binary output paths depend on the CMake generator (multi-configuration generators such as Visual Studio place executables under a `<Config>` subdirectory such as `Release`).

## Usage

### Generator (`LdpcMatrixGenerator`)

By default, the generator reads `config.toml` from the current working directory. Pass a path as the first argument to use a different file:

```sh
./build/src/LdpcMatrixGenerator example/config.toml
```

All configuration options and defaults are documented in [Configuration](docs/Configuration.md); see [`example/config.toml`](example/config.toml) for a complete example. Note that `OutputPath` is resolved relative to the process working directory, not relative to the configuration file.

#### Graceful shutdown

Press `Ctrl+C` (or send `SIGINT` on POSIX systems) to stop the generator gracefully. Workers finish their in-flight matrix evaluations, request queues are closed, and the record thread drains all remaining results before exiting. Shutdown latency therefore depends on the runtime of the active evaluations.

### Command-line utility (`LdpcMatrixCommand`)

Use `--help` to inspect available subcommands and flags:

```sh
./build/src/command/LdpcMatrixCommand --help
```

| Subcommand | Description |
| --- | --- |
| `head` | Displays metadata stored in the experiment's TOML header. |
| `list` | Prints the recorded failure rate for each matrix index. |
| `analyze` | Computes percentiles, mean, population variance, and sample variance over recorded failure rates. |
| `replay` | Reconstructs a matrix and prints it to standard output. |
| `export` | Reconstructs a matrix and writes its non-zero element locations to a binary file. |

Each experiment creates three files sharing a common prefix (e.g., `out/1797970000.lmg`). Pass this common prefix—without the final `.toml`/`.data`/`.seed` extension—as the record argument:

```sh
LdpcMatrixCommand head out/1797970000.lmg
LdpcMatrixCommand list out/1797970000.lmg
LdpcMatrixCommand analyze out/1797970000.lmg
LdpcMatrixCommand replay out/1797970000.lmg 42
LdpcMatrixCommand export out/1797970000.lmg 42 matrix.bin
```

By default, `replay` and `export` read the per-matrix seed from `.lmg.seed`. Pass `--not-seed` when the seed file is unavailable to derive the seed deterministically from the base seed in `.lmg.toml` (advancing `std::mt19937_64` by the matrix index):

```sh
LdpcMatrixCommand replay out/1797970000.lmg 42 --not-seed
LdpcMatrixCommand export out/1797970000.lmg 42 matrix.bin --not-seed
```

The `export` command writes a flat sequence of `uint64_t` values, one per non-zero element, encoded as `row * matrix_width + column`. No dimensions or file header are embedded; read the matrix dimensions from `.lmg.toml` to interpret the output.

## Experiment records

An experiment produces three files named with a one-second-precision Unix timestamp:

```text
out/1797970000.lmg.toml
out/1797970000.lmg.data
out/1797970000.lmg.seed
```

> **Note:** Do not launch multiple generator instances targeting the same output directory within the same second, or their output filenames will collide.

| File | Contents |
| --- | --- |
| `.lmg.toml` | TOML metadata: format/program version, base seed, generation method, matrix dimensions, and method parameters. |
| `.lmg.data` | Raw sequence of C++ `double` values representing each matrix's failure rate (in percent) at its assigned index offset. |
| `.lmg.seed` | Raw sequence of C++ `uint64_t` values storing the seed used to generate the matrix at each index. |

Because worker threads can finish out of order, matrix indices are assigned prior to evaluation. The record thread writes each result directly to its index-derived offset and leaves zero-valued placeholders in intervening slots until earlier evaluations complete.

- **Reproducibility scope:** `.lmg.toml` captures everything needed to reconstruct a matrix for supported generation methods, but does not record the test-data seed or all channel/decoder parameters required to reproduce exact decoding error rates.
- **Portability:** `.lmg.data` and `.lmg.seed` store native binary `double` and `uint64_t` representations without endianness conversion.

## systemd integration (Linux)

On Linux, the generator integrates with `systemd` via `sd_notify`:

- Sends `READY=1` after test-data and noise pre-generation finishes and worker threads start.
- Reports the number of completed matrices through the service `STATUS` field, updated at intervals configured by `SystemdStatusUpdateInterval`.

Recommended unit configuration for background batch runs:

```ini
[Unit]
Description=LDPC Matrix Generator

[Service]
Type=notify
NotifyAccess=main
ExecStart=/opt/ldpc-matrix-generator/LdpcMatrixGenerator /etc/ldpc-matrix-generator/config.toml
WorkingDirectory=/var/lib/ldpc-matrix-generator
KillSignal=SIGINT
CPUWeight=idle
# Pre-generating large DataBlockCount datasets occurs before READY=1; increase if startup exceeds the default timeout.
TimeoutStartSec=infinity
TimeoutStopSec=infinity

[Install]
WantedBy=multi-user.target
```

- `Type=notify` & `NotifyAccess=main`: Allows `systemd` to wait for initialization completion (`READY=1`) and accept status updates from the main process and its threads.
- `KillSignal=SIGINT`: Required for graceful shutdown, as the POSIX signal handler listens for `SIGINT` rather than `systemd`'s default `SIGTERM`.
- `CPUWeight=idle`: Runs background experiments at idle CPU priority (on cgroup v2; equivalent to minimum CPU weight on cgroup v1).
- `TimeoutStartSec=infinity`: Prevents `systemd` from aborting startup if pre-generating test data and noise samples for large `DataBlockCount` values takes longer than the default start timeout.
- `TimeoutStopSec=infinity`: Prevents `systemd` from sending `SIGKILL` while active matrix evaluations finish and queued results are flushed (with the trade-off that an unresponsive process would wait indefinitely on stop).

Refer to [`systemd.service`](https://www.freedesktop.org/software/systemd/man/latest/systemd.service.html) and [`systemd.resource-control`](https://www.freedesktop.org/software/systemd/man/latest/systemd.resource-control.html) for details.

## Design notes

### NMS sentinel value

The NMS decoder initializes the first and second minimum magnitudes at each check node using a large finite sentinel (`std::numeric_limits<double>::max() / 2`) rather than `+inf`.

When a check node has degree 1, its single outgoing message magnitude retains the second-minimum sentinel. Initializing with `+inf` would emit an infinite message, causing an `inf - inf` subtraction and propagating `NaN` on subsequent iterations. Using `max() / 2` avoids `+inf` emission while remaining far larger than normal LLR values (so it is reliably replaced during minimum selection) and preserving numerical headroom against overflowing to `+inf` during message accumulation. This guards against the degree-1 sentinel failure mode for ordinary inputs, though it is not a general bound against overflow from arbitrarily extreme channel parameters.

### File-offset bounds

The `.lmg.data` and `.lmg.seed` writers index into files at `matrix_index * sizeof(double)` and `matrix_index * sizeof(uint64_t)` respectively, converting the byte offset to a signed stream position (`std::streamoff`).

On 64-bit platforms, the signed 64-bit offset limit is `INT64_MAX / 8` ($\approx 1.15 \times 10^{18}$ matrix indices). Even at an aggressive sustained rate of one million matrices per second, exhausting this address space would require roughly 36,500 years of continuous execution. Because this limit lies well beyond any realistic service lifetime, the recording hot path omits an explicit bounds-check branch.

## Testing and CI

Unit tests are built when `BUILD_TESTING=ON`. The GoogleTest suite currently covers `DenseMatrix` initialization/access and `SparseMatrix` construction.

GitHub Actions CI builds and executes the test suite on Ubuntu, Windows, and macOS for pushes and pull requests targeting `main` and `dev`.

## License

Copyright (c) 2026-2027 PhiARC Inc. Licensed under the [Apache License 2.0](LICENSE).
