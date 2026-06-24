#pragma once
#include <cstdint>

#pragma pack(push, 1) // Ensure 1-byte alignment for strict packing

// 64-byte aligned tick to match typical CPU cache line size
// Fits exactly in one cache line
struct alignas(64) Tick {
    uint64_t timestamp; // 8 bytes, Nanoseconds since epoch
    double price;       // 8 bytes
    uint32_t volume;    // 4 bytes
    char symbol[8];     // 8 bytes (e.g., "AAPL\0\0\0\0")
    uint8_t side;       // 1 byte (1=Bid, 2=Ask)
    // 8 + 8 + 4 + 8 + 1 = 29 bytes
    // Padding to 64 bytes
    uint8_t padding[35]; 
};

// Check size at compile time
static_assert(sizeof(Tick) == 64, "Tick struct is not 64 bytes");

#pragma pack(pop)
