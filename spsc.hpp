// Aditya Engine - SPSC Lock-Free Queue - 35ns -> 11ns Target
// Author: Aditya Singh - IIT Madras (2027) - Talegaon, Pune
// C++17 - Cache-Line Padded - No Locks - Fast Access

#pragma once
#include <atomic>
#include <cstddef>
#include <cstdint>

template<typename T, size_t CAP = 1024>
class SPSCQueue {
private:
    // Cache line padding - 64 bytes - False sharing rokne ke liye
    alignas(64) std::atomic<size_t> head_{0};
    alignas(64) std::atomic<size_t> tail_{0};
    alignas(64) T buffer_[CAP];

public:
    SPSCQueue() = default;

    // Producer - Single thread only - O(1)
    bool push(const T& val) {
        size_t head = head_.load(std::memory_order_relaxed);
        size_t tail = tail_.load(std::memory_order_acquire);
        if (head - tail >= CAP) return false; // Full
        buffer_[head % CAP] = val;
        head_.store(head + 1, std::memory_order_release);
        return true;
    }

    // Consumer - Single thread only - O(1)
    bool pop(T& out) {
        size_t tail = tail_.load(std::memory_order_relaxed);
        size_t head = head_.load(std::memory_order_acquire);
        if (tail == head) return false; // Empty
        out = buffer_[tail % CAP];
        tail_.store(tail + 1, std::memory_order_release);
        return true;
    }

    bool empty() const {
        return head_.load(std::memory_order_acquire) ==
               tail_.load(std::memory_order_acquire);
    }
};