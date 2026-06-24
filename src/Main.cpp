#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <chrono>
#include <random>

#include "BitboardEngine.hpp"
#include "TickReplay.hpp"
#include "Logger.hpp"

static void print_sep(char c = '-', int w = 62) { std::cout << std::string(w, c) << "\n"; }

template<typename V>
static void print_metric(const std::string& label, V value, const std::string& unit = "") {
    std::cout << "  " << std::left << std::setw(38) << label << std::right << std::setw(16) << value;
    if (!unit.empty()) std::cout << "  " << unit;
    std::cout << "\n";
}

static void engine_microbench(int n_ticks)
{
    BitboardEngine eng;
    std::mt19937 rng(0xDEADBEEF);
    std::uniform_real_distribution<> u(0.0, 1.0);

    const auto t0 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < n_ticks; ++i) {
        bool up_A = (u(rng) > 0.45);
        bool up_B = (u(rng) > 0.50);
        eng.process_ticks(up_A, up_B);

        volatile int sync = eng.get_ticks_in_perfect_sync();
        volatile double corr = eng.calculate_directional_correlation();
        volatile int asym = eng.get_momentum_asymmetry();
        (void)sync; (void)corr; (void)asym; (void)up_A; (void)up_B;
    }
    const auto t1 = std::chrono::high_resolution_clock::now();
    const double ns_per_tick = static_cast<double>(std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count()) / static_cast<double>(n_ticks);

    print_sep('=');
    std::cout << "  BITBOARD ENGINE MICROBENCHMARK  (No I/O or Parsing Overhead)\n";
    print_sep('=');
    print_metric("Ticks processed", n_ticks);
    print_metric("Total time", std::chrono::duration_cast<std::chrono::nanoseconds>(t1-t0).count(), "ns");
    print_metric("Avg analytics cost", ns_per_tick, "ns/tick");
    print_sep();
}

int main(int argc, char* argv[])
{
    if (argc != 3) {
        Logger::log(LogLevel::CRITICAL, "MAIN", "Execution error: Missing target dataset tracks.");
        std::cout << "Usage: " << argv[0] << " <path_to_exchange_A_csv> <path_to_exchange_B_csv>\n";
        return 1;
    }

    std::string path_A = argv[1];
    std::string path_B = argv[2];

    Logger::log(LogLevel::INFO, "MAIN", "Target datasets found. Starting simulation...");

    TickReplay sim(path_A, path_B);
    RunResult result = sim.run();

    print_sep('=');
    std::cout << "  BITBOARD ENGINE: FINAL DATA SNAPSHOT\n";
    print_sep('=');
    print_metric("Lines read (Exchange A)", result.lines_read_A, "lines");
    print_metric("Lines read (Exchange B)", result.lines_read_B, "lines");
    print_metric("Parse errors / skipped lines", result.parse_errors, "");
    print_metric("Total matching ticks processed", result.ticks_processed, "ticks");
    print_sep();
    print_metric("Elapsed tracking execution time", result.elapsed_us, "µs");
    print_metric("System Throughput capacity", static_cast<long long>(result.throughput_ticks_per_s), "ticks/sec");
    print_sep('=');
    std::cout << "  BITBOARD ENGINE: REPLAY END STATE\n";
    print_sep('=');
    print_metric("Sync streak (Recent ticks)", result.final_sync_streak, "ticks");
    print_metric("Directional correlation metric", result.final_correlation, "[-1..+1]");
    print_metric("Momentum asymmetry delta", result.final_momentum_asym, "buy-bits");
    print_sep();

    engine_microbench(10000000);
    return 0;
}