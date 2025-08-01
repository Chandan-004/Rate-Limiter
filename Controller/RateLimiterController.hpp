#pragma once

#include "../Factory/RateLimiterFactory.hpp"
#include "../Enums/RateLimiterType.hpp"
#include "../Algorithms/TokenBucketStrategy.hpp"
#include "../Algorithms/FixedWindowStrategy.hpp"

#include <unordered_map>
#include <any>
#include <memory>
#include <string>

class RateLimiterController {
private:
    std::unique_ptr<IRateLimiter> rateLimiter;

public:
    RateLimiterController(RateLimiterType type,
        const std::unordered_map<std::string, std::any>& config) {
        rateLimiter = RateLimiterFactory::createRateLimiter(type);
        rateLimiter->updateConfiguration(config); 
    }

    bool allowRequest(const std::string& key = "") {
        return rateLimiter->giveAccess(key);
    }

    void shutdown() {
        rateLimiter->shutdown();
    }
};
