#pragma once
#include "ILoggableItem.hpp"
#include <optional>
#include <utility>

class LoggableItem : public ILoggableItem
{
public:
    void requestLog(std::string_view data)
    {
        logRequest = LogRequest {
            std::chrono::system_clock::now(), 
            std::string(data)
        };
    }

protected:

private:
    // hide unnecessary methods and types
    using ILoggableItem::Cache;
    using ILoggableItem::hasPendingLogRequest;
    using ILoggableItem::getLastLogCache;
    using ILoggableItem::setLastLogCache;

    std::optional<LogRequest> logRequest = std::nullopt;
    std::optional<Cache>  lastLogCache = std::nullopt;
    
    virtual bool logOnlyOnRequest() const override 
    {
        return false; 
    }
    virtual std::optional<LogRequest> takeLogRequest() override final
    {
        return std::exchange(logRequest, std::nullopt);
    }
    virtual bool hasPendingLogRequest() override final
    {
        return logRequest.has_value();
    }
    virtual std::optional<Cache> getLastLogCache()  override final
    {
        return lastLogCache;
    }
    virtual void setLastLogCache(const Cache &cache) override final
    {
        lastLogCache = cache;
    }
};  