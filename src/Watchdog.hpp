
#pragma once

#include <atomic>
#include <chrono>
#include <functional>
#include <thread>

class Watchdog
{
public:
    explicit Watchdog(
        unsigned int timeoutSeconds,
        std::function<void()> onTimeout);

    ~Watchdog();

    Watchdog(const Watchdog&) = delete;
    Watchdog& operator=(const Watchdog&) = delete;

    void feed();

private:
    const std::chrono::seconds timeout;
    std::function<void()> onTimeout;

    std::atomic<bool> running{true};
    std::atomic<std::chrono::steady_clock::time_point> lastFeed;

    std::thread worker;
};
