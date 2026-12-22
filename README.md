Append-only writes, crash recovery via checkpoint, segment-based GC.

# LogFS

LogFS is a portable, log-structured filesystem written from scratch in C++20.
It runs as an ordinary user-space process on a host OS and persists to a
bounded image — either in memory or a regular file — through one narrow
`BlockDevice` interface. It never touches raw devices and never needs root.

**Status:** W1 bootstrap. The repository contains the `BlockDevice` contract
and a buildable library skeleton. There is no runnable filesystem, test suite,
or CI yet.

## What it will do

- **Append-only writes.** `create`, `read`, `write`, and `unlink` append to the
  log tail instead of modifying data in place.
- **Checkpoint recovery.** A checkpoint region with two copies, generation
  numbers, and checksums; recovery picks the newest valid copy and discards a
  torn tail.
- **Segment cleaning.** Per-segment liveness summaries pick cold segments; live
  blocks are moved to a new segment before the old one is reclaimed.
- **Crash-consistency evidence.** A deterministic `FaultyBlockDevice` wrapper
  injects crash-before-write, torn-write, lost-flush, reordered-write, and
  mid-checkpoint failures.
- **Measured trade-offs.** Benchmarks report write amplification, throughput,
  recovery time, and GC overhead across segment size, checkpoint interval, and
  GC policy.

Out of scope: distribution, log compression, extreme performance, and
comparison against RocksDB.

## Repository layout

| Path | Purpose |
|---|---|
| `include/logfs/block_device.hpp` | Abstract storage interface: `read`, `write`, `flush` |
| `src/block_device.cpp` | Library translation unit (out-of-line `BlockDevice` destructor) |
| `CMakeLists.txt` | CMake project defining the `logfs` / `logfs::logfs` library target |
| `PLAN.md` | Project definition, milestones, and execution checklist |

## Requirements

- A C++20 compiler (GCC 12+, Clang 15+, or MSVC 2022+)
- CMake 3.20 or newer

## Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

The build currently produces the static library that the backends and tests
will link against. GoogleTest and CI are wired up later in W1.
