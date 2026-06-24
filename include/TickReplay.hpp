#pragma once

#include <string>
#include <cstdint>
#include "BitboardEngine.hpp"

// ============================================================
//  Schema A: exchange,symbol,timestamp,local_timestamp,id,side,price,amount
//  Schema B: exchange,symbol,timestamp,local_timestamp,id,side,price,amount
//  col 5 is for side
// ============================================================

struct RunResult
{
    uint64_t ticks_processed;        // Execution events fed to the engine
    uint64_t lines_read_A;           // Raw lines parsed from Exchange A
    uint64_t lines_read_B;           // Raw lines parsed from Exchange B
    uint64_t parse_errors;           // Skipped lines

    int      final_sync_streak;      // Current sequence of perfect agreement
    double   final_correlation;      // Hamming directional correlation [-1, +1]
    int      final_momentum_asym;    // Net directional buy-pressure imbalance

    double   elapsed_us;             // Processing time in microseconds
    double   throughput_ticks_per_s; // Execution throughput metrics
};

class TickReplay
{
public:
    explicit TickReplay(const std::string& file_A,
                        const std::string& file_B) noexcept;

    RunResult run();

    const BitboardEngine& engine() const noexcept { return engine_; }

private:
    static bool parse_tardis_line(const std::string& line, bool& out_is_up) noexcept;

    std::string     file_A_;
    std::string     file_B_;
    BitboardEngine  engine_;
};