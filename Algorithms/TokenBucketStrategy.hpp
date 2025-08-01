#pragma once

#include "IRateLimiter.hpp"
#include <unordered_map>
#include <any>
#include <mutex>
#include <chrono>
#include <string>

class TokenBucketStrategy : public IRateLimiter {
private:
    int capacity;
    int tokens;
    int refillRate; // tokens per second
    std::chrono::steady_clock::time_point lastRefillTime;
    std::mutex mtx;

public:
    TokenBucketStrategy(int cap, int rate)
        : capacity(cap), tokens(cap), refillRate(rate),
          lastRefillTime(std::chrono::steady_clock::now()) {}

    bool giveAccess(const std::string& key = "") override {
        std::lock_guard<std::mutex> lock(mtx);
        auto now = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::seconds>(now - lastRefillTime).count();
        int refillTokens = duration * refillRate;
        if (refillTokens > 0) {
            tokens = std::min(capacity, tokens + refillTokens);
            lastRefillTime = now;
        }

        if (tokens > 0) {
            tokens--;
            return true;
        }
        return false;
    }

    void updateConfiguration(const std::unordered_map<std::string, std::any>& config) override {
        if (auto it = config.find("capacity"); it != config.end())
            capacity = std::any_cast<int>(it->second);
        if (auto it = config.find("refillRate"); it != config.end())
            refillRate = std::any_cast<int>(it->second);
    }

    void shutdown() override {}
};
