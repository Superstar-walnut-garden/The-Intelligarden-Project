#pragma once
#include "ILoggableItem.hpp"
#include <optional>
#include <utility>

class LoggableItem : public ILoggableItem
{
public:
    virtual std::optional<std::string> takeLogRequest() override
    {
        return std::exchange(logData, std::nullopt);
    }
    virtual bool logOnlyOnRequest() const override 
    {
        return false; 
    }
    void requestLog(std::string logData) // add timepoint here!!!
    {
        this->logData = logData;
    }

protected:

private:
    std::optional<std::string> logData = std::nullopt;
};  