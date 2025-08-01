#pragma once

#include "../Algorithms/TokenBucketStrategy.hpp"
#include "../Algorithms/SlidingWindowLogStrategy.hpp"
#include "../Algorithms/FixedWindowStrategy.hpp"
#include "../Enums/RateLimiterType.hpp"
#include "../Algorithms/IRateLimiter.hpp"

#include <memory>

class RateLimiterFactory {
public:
    static std::unique_ptr<IRateLimiter> createRateLimiter(RateLimiterType type) {
        switch (type) {
            case RateLimiterType::TOKEN_BUCKET:
                return std::make_unique<TokenBucketStrategy>(10, 5);  // Adjust as needed
            case RateLimiterType::SLIDING_WINDOW_LOG:
                return std::make_unique<SlidingWindowLogStrategy>(10, 1000); // 1000 ms = 1 sec
            case RateLimiterType::FIXED_WINDOW:
                return std::make_unique<FixedWindowStrategy>(10, 1000); // 1000 ms
            default:
                return nullptr;
        }
    }
};
