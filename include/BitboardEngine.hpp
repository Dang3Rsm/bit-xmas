#pragma once

#include <cstdint>
#include <cmath>

class BitboardEngine
{
public:

    BitboardEngine() noexcept;
    void reset()    noexcept;

    void process_ticks(bool is_up_A, bool is_up_B) noexcept;

    int    get_ticks_in_perfect_sync()       const noexcept;

    double calculate_directional_correlation() const noexcept;

    int    get_momentum_asymmetry()           const noexcept;

    uint64_t raw_A() const noexcept { return exchange_A_events; }
    uint64_t raw_B() const noexcept { return exchange_B_events; }

    uint64_t tick_count() const noexcept { return n_ticks_; }

private:
    uint64_t exchange_A_events;   // shift register: exchange A
    uint64_t exchange_B_events;   // shift register: exchange B
    uint64_t n_ticks_;            // total ticks ingested
};