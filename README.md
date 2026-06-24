# Bitboard-Accelerated Cross-Exchange Arbitrage Simulation Engine

`bit-xmas` is a C++20, zero-runtime-allocation simulation engine that replays dual market data feeds and extracts real-time arbitrage signals using CPU bitwise primitives (`POPCNT`, `TZCNT`) in **O(1) time and 16 bytes of state**.

---

## Classes

### BitboardEngine (16-Byte Register State)
Encodes the last 64 trades as a shift register inside CPU workspace counters. A `1` bit represents a buy, and a `0` bit represents a sell.

* **Sync Streak (`TZCNT`)**: Counts consecutive matching ticks from right to left (most recent backward) using a single-cycle hardware `__builtin_ctzll` call on the `XOR` delta of the bitboards.
* **Directional Correlation (`POPCNT`)**: Uses `__builtin_popcountll` on the `XOR` mask to compute the bitwise Hamming Distance.
* **Momentum Asymmetry**: Subtracts the total buy bits of Exchange B from Exchange A via popcounts to identify buy pressure instantly.

### TickReplay
* **Custom Tokenizer**: Scans raw data lines using character pointers (`const char*`) to avoid dynamic string allocations.
* **Two-Pointer Intersect Loop**: Advances asymmetric streams independently until a matching trade pair is extracted. If a stream hits EOF, it gracefully couples with a neutral state.

---

## Build & Run

### Requirements
* GCC ≥ 12 or Clang ≥ 15
* CMake ≥ 3.20
* Linux / macOS x86-64 (`-march=native` is applied to unlock hardware bits natively)

### Compile
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

### Execute

```bash
./arb_engine path/to/ExchangeA.csv path/to/ExchangeB.csv
```

or use the `run.sh` 

```bash
cd build && make -j$(nproc) && cd .. && ./run.sh >> result.txt
```

---

## Performance Footprint

The performance is from the test data (2 datasets) and host CPU stress testing

```text
==============================================================
  BITBOARD ENGINE: FINAL DATA SNAPSHOT
==============================================================
  Lines read (Exchange A)               2197332  lines
  Lines read (Exchange B)                185059  lines
  Parse errors / skipped lines                 2  
  Total matching ticks processed        2197331  ticks
--------------------------------------------------------------
  Elapsed tracking execution time        135984  µs
  System Throughput capacity           16158729  ticks/sec
==============================================================
  BITBOARD ENGINE: REPLAY END STATE
==============================================================
  Ticks processed                      10000000
  Total time                          178938666  ns
  Avg analytics cost                    17.8939  ns/tick
--------------------------------------------------------------

```

At **~17.8 nanoseconds per update** for all analytics simultaneously, the system easily meets the strict constraints required for low-latency pipelines.
