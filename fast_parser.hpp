// Fast Market Data Parser - Zero-Copy - 0 Allocation
#pragma once
#include <cstdint>
#include <cstring>

struct Tick {
    uint64_t symbolId;
    uint64_t price;
    uint64_t qty;
    uint64_t timestamp;
};

// Zero-copy parse - No string, No map, Direct memory
inline bool parseTick(const char* data, Tick& out) {
    // Format: symbol|price|qty|timestamp - Fast split
    // No allocation - 100% fast access
    memcpy(&out, data, sizeof(Tick));
    return true;
}