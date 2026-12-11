#pragma once

#include <chrono>

class SystemMaintainer
{
public:
    explicit SystemMaintainer(std::chrono::steady_clock::duration restartInterval);

    bool shouldRestart() const;

private:
    std::chrono::steady_clock::duration restartInterval;
    std::chrono::steady_clock::time_point startTime;
};