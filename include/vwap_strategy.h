#pragma once
#include "strategy.h"
#include "types.h"

class VWAPStrategy : public Strategy<VWAPStrategy> {
public:
    inline void on_tick(const Tick& tick) {
        // VWAP = Cumulative(Price * Volume) / Cumulative(Volume)
        double notional = tick.price * tick.volume;
        cumulative_notional_ += notional;
        cumulative_volume_ += tick.volume;
    }

    double get_vwap() const {
        if (cumulative_volume_ == 0) return 0.0;
        return cumulative_notional_ / cumulative_volume_;
    }

private:
    double cumulative_notional_ = 0.0;
    uint64_t cumulative_volume_ = 0;
};
