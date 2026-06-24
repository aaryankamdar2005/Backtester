#pragma once
#include "types.h"

class MatchingEngine {
public:
    inline void process_tick(const Tick& tick) {
        // Extremely lightweight mock of an order book update based on tick data
        if (tick.side == 1) { // 1 for Bid
            best_bid_ = tick.price;
        } else if (tick.side == 2) { // 2 for Ask
            best_ask_ = tick.price;
        }
    }

    double get_best_bid() const { return best_bid_; }
    double get_best_ask() const { return best_ask_; }

private:
    double best_bid_ = 0.0;
    double best_ask_ = 0.0;
};
