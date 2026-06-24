#include "TickReplay.hpp"
#include "Logger.hpp"
#include <fstream>
#include <chrono>
#include <stdexcept>

TickReplay::TickReplay(const std::string& file_A,
                       const std::string& file_B) noexcept
    : file_A_{file_A}
    , file_B_{file_B}
    , engine_{}
{}

bool TickReplay::parse_tardis_line(const std::string& line, bool& out_is_up) noexcept
{
    if (line.empty() || line[0] == 'i' || line[0] == 'e') return false;

    const char* p     = line.data();
    const char* end   = p + line.size();
    int         col   = 0;            
    const char* tok_s = p;            

    while (true)
    {
        const char* tok_e = tok_s;
        while (tok_e < end && *tok_e != ',') ++tok_e;

        // Column 5 is the side
        if (col == 5)
        {
            if (tok_s < tok_e) {
                // b for buy
                out_is_up = (*tok_s == 'b'); 
                return true; 
            }
            return false;
        }

        if (tok_e >= end) break;   
        tok_s = tok_e + 1;         
        ++col;
    }
    return false;
}

RunResult TickReplay::run()
{
    engine_.reset();

    std::ifstream fa(file_A_);
    std::ifstream fb(file_B_);

    if (!fa.is_open()) throw std::runtime_error("Failed to open Exchange A: " + file_A_);
    if (!fb.is_open()) throw std::runtime_error("Failed to open Exchange B: " + file_B_);

    std::string line_A;
    std::string line_B;
    line_A.reserve(256);
    line_B.reserve(256);

    uint64_t ticks_processed = 0;
    uint64_t lines_read_A    = 0;
    uint64_t lines_read_B    = 0;
    uint64_t parse_errors    = 0;

    const auto t_start = std::chrono::high_resolution_clock::now();

    Logger::log(LogLevel::INFO, "SIMULATOR", "Starting the tracking engine.");

    bool eof_A = false;
    bool eof_B = false;

    while (true)
    {
        bool is_up_A = false;
        bool is_up_B = false;
        bool got_A   = false;
        bool got_B   = false;

        while (!eof_A && !got_A)
        {
            if (!std::getline(fa, line_A)) { 
                eof_A = true; 
                Logger::log(LogLevel::WARN, "FEED_HANDLER", "Exchange A feed channel hit EOF.");
                break; 
            }
            ++lines_read_A;
            if (parse_tardis_line(line_A, is_up_A)) got_A = true;
            else if (!line_A.empty() && line_A[0] != 'e') ++parse_errors; // e for exchange
        }

        while (!eof_B && !got_B)
        {
            if (!std::getline(fb, line_B)) { 
                eof_B = true; 
                Logger::log(LogLevel::WARN, "FEED_HANDLER", "Exchange B feed channel hit EOF.");
                break; 
            }
            ++lines_read_B;
            if (parse_tardis_line(line_B, is_up_B)) got_B = true;
            else if (!line_B.empty() && line_B[0] != 'e') ++parse_errors; // e for exchange
        }

        if (eof_A && eof_B && !got_A && !got_B) break;

        int sync_before = engine_.get_ticks_in_perfect_sync();

        engine_.process_ticks(is_up_A, is_up_B);

        int sync_after = engine_.get_ticks_in_perfect_sync();

        // Visual print block
        if (ticks_processed % 50000 == 0) {
            std::cout << "[Tick " << ticks_processed << "] "
                    << "Sync Streak: " << sync_after << " | "
                    << "Correlation: " << engine_.calculate_directional_correlation() << " | "
                    << "Asymmetry: " << engine_.get_momentum_asymmetry() << "\n";
        }

        // Arbitrage trigger
        if (!eof_A && !eof_B) {
            if (sync_before == 64 && sync_after < 8) {
                Logger::log(LogLevel::CRITICAL, "ARBITRAGE_CORE", "Cross-exchange lag detected.");
            }
        }

        ++ticks_processed;
    }

    Logger::log(LogLevel::INFO, "SIMULATOR", "Tracking finished successfully.");

    const auto t_end = std::chrono::high_resolution_clock::now();
    const double elapsed_us = static_cast<double>(std::chrono::duration_cast<std::chrono::nanoseconds>(t_end - t_start).count()) / 1000.0;
    const double elapsed_s  = elapsed_us / 1000000.0;
    const double throughput = (elapsed_s > 0.0) ? static_cast<double>(ticks_processed) / elapsed_s : 0.0;

    return RunResult{
        .ticks_processed        = ticks_processed,
        .lines_read_A           = lines_read_A,
        .lines_read_B           = lines_read_B,
        .parse_errors           = parse_errors,
        .final_sync_streak      = engine_.get_ticks_in_perfect_sync(),
        .final_correlation      = engine_.calculate_directional_correlation(),
        .final_momentum_asym    = engine_.get_momentum_asymmetry(),
        .elapsed_us             = elapsed_us,
        .throughput_ticks_per_s = throughput
    };
}