#pragma once

#include "IRateLimiter.hpp"
#include <unordered_map>
#include <deque>
#include <mutex>
#include <chrono>
#include <string>
#include <any>

class SlidingWindowLogStrategy : public IRateLimiter {
private:
    int requestLimit;
    std::chrono::milliseconds windowSize;
    std::mutex mtx;

    std::unordered_map<std::string, std::deque<std::chrono::steady_clock::time_point>> logs;

public:
    SlidingWindowLogStrategy(int limit, int windowMillis)
        : requestLimit(limit), windowSize(windowMillis) {}

    bool giveAccess(const std::string& key = "") override {
        std::lock_guard<std::mutex> lock(mtx);
        auto now = std::chrono::steady_clock::now();
        auto& q = logs[key];

        while (!q.empty() && (now - q.front() > windowSize)) {
            q.pop_front();
        }

        if (q.size() < requestLimit) {
            q.push_back(now);
            return true;
        }

        return false;
    }

    void updateConfiguration(const std::unordered_map<std::string, std::any>& config) override {
        std::lock_guard<std::mutex> lock(mtx);

        if (auto it = config.find("requestLimit"); it != config.end()) {
            requestLimit = std::any_cast<int>(it->second);
        }

        if (auto it = config.find("windowSize"); it != config.end()) {
            int windowMillis = std::any_cast<int>(it->second);
            windowSize = std::chrono::milliseconds(windowMillis);
        }
    }

    void shutdown() override {}
};
