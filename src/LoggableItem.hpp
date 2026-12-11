#pragma once
#include "ILoggableItem.hpp"
#include <optional>
#include <utility>

class LoggableItem : public ILoggableItem
{
public:
    virtual std::optional<LogRequest> takeLogRequest() override
    {
        return std::exchange(logRequest, std::nullopt);
    }
    virtual bool logOnlyOnRequest() const override 
    {
        return false; 
    }
    void requestLog(std::string_view data)
    {
        logRequest = LogRequest {
            std::chrono::system_clock::now(), 
            std::string(data)
        };
    }

protected:

private:
    std::optional<LogRequest> logRequest = std::nullopt;
};  