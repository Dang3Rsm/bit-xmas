#include "BitboardEngine.hpp"

BitboardEngine::BitboardEngine() noexcept
    : exchange_A_events{0}
    , exchange_B_events{0}
    , n_ticks_{0}
{}

void BitboardEngine::reset() noexcept
{
    exchange_A_events = 0;
    exchange_B_events = 0;
    n_ticks_          = 0;
}

// --------------------------------------------------------
//  Shift both registers left by 1 (drops MSB)
//  then OR in the new event at the LSB.
// --------------------------------------------------------

void BitboardEngine::process_ticks(bool is_up_A, bool is_up_B) noexcept
{
    exchange_A_events = (exchange_A_events << 1) | static_cast<uint64_t>(is_up_A);
    exchange_B_events = (exchange_B_events << 1) | static_cast<uint64_t>(is_up_B);
    ++n_ticks_;
}

// --------------------------------------------------------
//  How many trailing zeros the XOR has when
//  read from the LSB (most-recent) end.
//
//  __builtin_ctzll(x):  counts trailing zeros in x.
//  Special case: if XOR == 0 the exchanges agreed on ALL 64
//  ticks; return 64.
// --------------------------------------------------------

int BitboardEngine::get_ticks_in_perfect_sync() const noexcept
{
    const uint64_t drift = exchange_A_events ^ exchange_B_events;
    if (drift == 0ULL)
        return 64;                        
    return __builtin_ctzll(drift);     
}

// --------------------------------------------------------
//  Hamming distance H = popcount(A XOR B) counts disagreeing bits.
//  Agreement count   = 64 - H.
//
//  Map to [-1, +1]:
//    correlation = (agreements - disagreements) / 64
//               = (64 - H - H) / 64
//               = 1 - 2H/64
// --------------------------------------------------------

double BitboardEngine::calculate_directional_correlation() const noexcept
{
    const uint64_t diff_bits    = exchange_A_events ^ exchange_B_events;
    const int      hamming_dist = __builtin_popcountll(diff_bits);
    return (64.0 - 2.0 * static_cast<double>(hamming_dist)) / 64.0;
}

// --------------------------------------------------------
//  popcount(A) = number of uptick bits in exchange A's window.
//  popcount(B) = same for exchange B.
//
//  Signed difference:
//    > 0  →  A carrying more buy pressure
//    < 0  →  B carrying more buy pressure
//    = 0  →  symmetric momentum
// --------------------------------------------------------

int BitboardEngine::get_momentum_asymmetry() const noexcept
{
    const int pop_A = __builtin_popcountll(exchange_A_events);
    const int pop_B = __builtin_popcountll(exchange_B_events);
    return pop_A - pop_B;
}