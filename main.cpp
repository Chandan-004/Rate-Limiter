#include <iostream>
#include <unordered_map>
#include <any>
#include <memory>
#include <thread>
#include <chrono>

// Include necessary files
#include "Enums/RateLimiterType.hpp"
#include "Factory/RateLimiterFactory.hpp"
#include "Algorithms/IRateLimiter.hpp"

int main() {
    // Choose which rate limiter strategy to use
    RateLimiterType type = RateLimiterType::TOKEN_BUCKET;

    // Configuration settings
    std::unordered_map<std::string, std::any> config = {
        {"capacity", 5},
        {"refillRate", 1} // tokens per second
    };

    // Create the rate limiter
    std::shared_ptr<IRateLimiter> rateLimiter = RateLimiterFactory::createRateLimiter(type);
    if (!rateLimiter) {
        std::cerr << "Failed to create rate limiter!" << std::endl;
        return 1;
    }

    // Apply configuration
    rateLimiter->updateConfiguration(config);

    std::cout << "Testing 10 requests:\n";

    for (int i = 1; i <= 10; ++i) {
        bool allowed = rateLimiter->giveAccess("user1");

        std::cout << "Request " << i << ": " << (allowed ? "Allowed" : "Denied") << std::endl;

        std::this_thread::sleep_for(std::chrono::milliseconds(500)); // wait 0.5 second between requests
    }

    // Cleanup
    rateLimiter->shutdown();

    return 0;
}
