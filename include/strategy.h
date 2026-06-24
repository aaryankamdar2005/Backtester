#pragma once
#include "types.h"

// CRTP Strategy Interface
// We use Curiously Recurring Template Pattern to achieve static polymorphism,
// eliminating vtable lookup overhead for nanosecond-level latency.
template <typename Derived>
class Strategy {
public:
    inline void process_tick(const Tick& tick) {
        // Static dispatch to the derived class's on_tick implementation
        static_cast<Derived*>(this)->on_tick(tick);
    }
};
