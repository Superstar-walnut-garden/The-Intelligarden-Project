#pragma once

#include <string>
#include <vector>
#include <optional>
#include <chrono>
#include <ctime>

class ILoggableItem
{
public:
    struct LogRequest
    {
        std::chrono::system_clock::time_point timestamp;
        std::string data;
    };
    struct Cache 
    {
        std::string data;
        std::chrono::system_clock::time_point timestamp;
    };

    virtual std::string getName() const = 0;
    virtual uint64_t getId() const = 0;
    virtual uint64_t getInterval() const = 0;
    virtual bool logOnlyOnChange() const = 0;
    virtual bool logOnlyOnRequest() const = 0;
    virtual std::string getData() const = 0;
    virtual bool isLoggingEnabled() const = 0;
    virtual std::optional<LogRequest> takeLogRequest() = 0;
    virtual bool hasPendingLogRequest() = 0;
    virtual std::optional<Cache> getLastLogCache() = 0;
    virtual void setLastLogCache(const Cache &cache) = 0;

    virtual ~ILoggableItem() = default; // this line is super important. Never forget it!
};