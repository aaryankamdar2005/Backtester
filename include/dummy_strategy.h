#pragma once
#include "strategy.h"
#include "types.h"
#include <cstdint>

class DummyStrategy : public Strategy<DummyStrategy> {
public:
    inline void on_tick(const Tick& tick) {
        // Minimal logic to represent a momentum trigger
        // We do minimal work here to just keep the CPU hot and prevent 
        // the compiler from optimizing out the loop.
        total_volume_ += tick.volume;
        last_price_ = tick.price;
    }

    uint64_t get_total_volume() const { return total_volume_; }
    double get_last_price() const { return last_price_; }

private:
    uint64_t total_volume_ = 0;
    double last_price_ = 0.0;
};
