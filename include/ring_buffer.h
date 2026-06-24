#pragma once
#include <cstdint>
#include <cstddef>

// A fast, pre-allocated statically sized ring buffer.
// Completely avoids heap allocations during the critical path.
template <typename T, size_t Capacity>
class RingBuffer {
public:
    RingBuffer() : head_(0), tail_(0), count_(0) {}

    // Disable copy
    RingBuffer(const RingBuffer&) = delete;
    RingBuffer& operator=(const RingBuffer&) = delete;

    inline bool push(const T& item) {
        if (count_ >= Capacity) {
            return false; // Buffer full
        }
        buffer_[tail_] = item;
        tail_ = (tail_ + 1) % Capacity;
        ++count_;
        return true;
    }

    inline bool pop(T& out_item) {
        if (count_ == 0) {
            return false; // Buffer empty
        }
        out_item = buffer_[head_];
        head_ = (head_ + 1) % Capacity;
        --count_;
        return true;
    }

    inline bool empty() const {
        return count_ == 0;
    }

    inline size_t size() const {
        return count_;
    }

private:
    T buffer_[Capacity];
    size_t head_;
    size_t tail_;
    size_t count_;
};
