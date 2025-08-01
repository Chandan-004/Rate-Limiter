#pragma once

#include <string>
#include <unordered_map>
#include <any>

class IRateLimiter {
public:
    virtual bool giveAccess(const std::string& key = "") = 0;

    virtual void updateConfiguration(const std::unordered_map<std::string, std::any>& config) = 0;

    virtual void shutdown() = 0;

    virtual ~IRateLimiter() = default;
};
