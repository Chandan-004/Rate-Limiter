#pragma once

#include "IRateLimiter.hpp"
#include <unordered_map>
#include <chrono>
#include <mutex>
#include <string>

class FixedWindowStrategy : public IRateLimiter {
private:
    int requestLimit;
    std::chrono::milliseconds windowSize;
    std::mutex mtx;

    std::unordered_map<std::string, int> requestCounts;
    std::unordered_map<std::string, std::chrono::steady_clock::time_point> windowStart;

public:
    FixedWindowStrategy(int limit, int windowMillis)
        : requestLimit(limit), windowSize(windowMillis) {}

    bool giveAccess(const std::string& key = "") override {
        std::lock_guard<std::mutex> lock(mtx);
        auto now = std::chrono::steady_clock::now();

        if (windowStart.find(key) == windowStart.end() || 
            now - windowStart[key] > windowSize) {
            windowStart[key] = now;
            requestCounts[key] = 0;
        }

        if (requestCounts[key] < requestLimit) {
            ++requestCounts[key];
            return true;
        }

        return false;
    }

    void updateConfiguration(const std::unordered_map<std::string, std::any>& config) override {
        if (auto it = config.find("requestLimit"); it != config.end())
            requestLimit = std::any_cast<int>(it->second);
        if (auto it = config.find("windowSize"); it != config.end()) {
            int windowMillis = std::any_cast<int>(it->second);
            windowSize = std::chrono::milliseconds(windowMillis);
        }

    }

    void shutdown() override {}
};
