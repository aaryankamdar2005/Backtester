#pragma once
#include "strategy.h"
#include "types.h"

class MomentumStrategy : public Strategy<MomentumStrategy> {
public:
    inline void on_tick(const Tick& tick) {
        // Fast and Slow Exponential Moving Average simulation
        constexpr double alpha_fast = 0.1;
        constexpr double alpha_slow = 0.01;

        if (fast_ema_ == 0.0) {
            fast_ema_ = tick.price;
            slow_ema_ = tick.price;
        } else {
            fast_ema_ = (tick.price - fast_ema_) * alpha_fast + fast_ema_;
            slow_ema_ = (tick.price - slow_ema_) * alpha_slow + slow_ema_;
        }

        // Detect crossover
        bool is_fast_above = fast_ema_ > slow_ema_;
        if (is_fast_above && !was_fast_above_) {
            crossover_count_++;
            // Buy 1 unit on upward crossover
            position_ += 1;
            cash_ -= tick.price;
        } else if (!is_fast_above && was_fast_above_) {
            crossover_count_++;
            // Sell 1 unit on downward crossover
            position_ -= 1;
            cash_ += tick.price;
        }
        was_fast_above_ = is_fast_above;
        last_price_ = tick.price;
    }

    uint64_t get_crossovers() const { return crossover_count_; }
    double get_pnl() const { return cash_ + (position_ * last_price_); }

private:
    double fast_ema_ = 0.0;
    double slow_ema_ = 0.0;
    bool was_fast_above_ = false;
    uint64_t crossover_count_ = 0;
    
    // PnL Tracking
    double cash_ = 0.0;
    int position_ = 0;
    double last_price_ = 0.0;
};
