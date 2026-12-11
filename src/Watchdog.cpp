
#include "Watchdog.hpp"

#include <utility>

/**
 * @brief Constructs and starts the watchdog monitoring thread.
 *
 * @param timeoutSeconds Maximum allowed time between heartbeat updates.
 * @param onTimeout Callback executed when the watchdog times out.
 */
Watchdog::Watchdog(unsigned int timeoutSeconds, std::function<void()> onTimeout)
    : timeout(timeoutSeconds),
      onTimeout(std::move(onTimeout)),
      lastFeed(std::chrono::steady_clock::now()),
      worker([this]
      {
          while (running)
          {
              std::this_thread::sleep_for(
                  std::chrono::milliseconds(100));

              if (not running)
                  break;

              if (std::chrono::steady_clock::now() - lastFeed.load() >= timeout)
              {
                  running = false;
                  this->onTimeout();
                  break;
              }
          }
      })
{
}

/**
 * @brief Stops the watchdog and joins its monitoring thread.
 */
Watchdog::~Watchdog()
{
    running = false;

    if (worker.joinable())
        worker.join();
}

/**
 * @brief Updates the main thread heartbeat.
 *
 * Call this periodically from the main application loop.
 */
void Watchdog::feed()
{
    lastFeed = std::chrono::steady_clock::now();
}
