#include "SystemMaintainer.hpp"

/**
 * @brief Initializes the periodic restart timer.
 */
SystemMaintainer::SystemMaintainer(std::chrono::steady_clock::duration restartInterval)
    : restartInterval(restartInterval),
      startTime(std::chrono::steady_clock::now())
{
}

/**
 * @brief Checks whether the restart interval has elapsed.
 */
bool SystemMaintainer::shouldRestart() const
{
    return std::chrono::steady_clock::now() - startTime >= restartInterval;
}
