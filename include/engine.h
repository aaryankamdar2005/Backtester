#pragma once
#include "types.h"
#include "matching_engine.h"

// The central backtest engine
// Templated on StrategyType to utilize static polymorphism (CRTP)
template <typename StrategyType>
class BacktestEngine {
public:
    BacktestEngine(StrategyType& strategy, MatchingEngine& matcher)
        : strategy_(strategy), matcher_(matcher) {}

    // Process a contiguous array of ticks (e.g., from mmap) directly.
    // This is a true zero-copy hot path.
    inline void run(const Tick* ticks, size_t num_ticks) {
        for (size_t i = 0; i < num_ticks; ++i) {
            const Tick& tick = ticks[i];
            
            // Simulate order fills
            matcher_.process_tick(tick);
            
            // Trigger strategy logic
            strategy_.process_tick(tick);
        }
    }

private:
    StrategyType& strategy_;
    MatchingEngine& matcher_;
};
