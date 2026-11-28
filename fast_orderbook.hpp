// Aditya Engine - Fast Order Book - O(1) Access - 5ns Target
// Author: Aditya Singh - IIT Madras (2027) - Talegaon, Pune
// C++17 - Cache-Friendly - No Map - Array Based

#pragma once
#include <cstdint>
#include <cstring>
#include <atomic>

struct Order {
    uint64_t id;
    uint64_t price;
    uint64_t qty;
    char side; // 'B' = Buy, 'S' = Sell
};

class FastOrderBook {
private:
    // Price levels - Array - O(1) access - Map se 100x tez
    static constexpr int MAX_PRICE = 100000;
    alignas(64) uint64_t buyQty_[MAX_PRICE] = {0};
    alignas(64) uint64_t sellQty_[MAX_PRICE] = {0};
    alignas(64) std::atomic<uint64_t> bestBid_{0};
    alignas(64) std::atomic<uint64_t> bestAsk_{UINT64_MAX};

public:
    // Add Order - O(1) - Fast Access
    void add(const Order& o) {
        if (o.side == 'B') {
            buyQty_[o.price] += o.qty;
            uint64_t cur = bestBid_.load(std::memory_order_relaxed);
            if (o.price > cur) bestBid_.store(o.price, std::memory_order_relaxed);
        } else {
            sellQty_[o.price] += o.qty;
            uint64_t cur = bestAsk_.load(std::memory_order_relaxed);
            if (o.price < cur) bestAsk_.store(o.price, std::memory_order_relaxed);
        }
    }

    // Match - O(1) - Best Bid / Ask check
    bool canMatch() const {
        return bestBid_.load(std::memory_order_relaxed) >=
               bestAsk_.load(std::memory_order_relaxed);
    }

    // Get Best - O(1) - No loop
    uint64_t bestBid() const { return bestBid_.load(std::memory_order_relaxed); }
    uint64_t bestAsk() const { return bestAsk_.load(std::memory_order_relaxed); }
    uint64_t spread() const { return bestAsk() - bestBid(); }
};