#include "SystemShutdownService.hpp"

#include <utility>
#include <Arduino.h>
/**
 * @brief Initializes the service with restart and shutdown actions.
 */
SystemShutdownService::SystemShutdownService(
    std::function<void()> restartAction,
    std::function<void()> shutdownAction
)
    : restartAction(std::move(restartAction)),
      shutdownAction(std::move(shutdownAction))
{
}

/**
 * @brief Registers an object participating in system shutdown.
 * 
 * @param object The shutdown-aware object to register.
 */
void SystemShutdownService::registerShutdownAwareObject(SystemShutdownAware& shutdownAware)
{
    shutdownAwareObjects.push_back(&shutdownAware);
}

/**
 * @brief Requests a graceful restart.
 */
void SystemShutdownService::requestRestart()
{
    if (pendingOperation == Operation::None)
        pendingOperation = Operation::Restart;
}

/**
 * @brief Requests a graceful shutdown.
 */
void SystemShutdownService::requestShutdown()
{
    if (pendingOperation == Operation::None)
        pendingOperation = Operation::Shutdown;
}

/**
 * @brief Forces an immediate restart, optionally preparing registered objects.
 * 
 * @param prepareAll If true, registered shutdown-aware objects will be prepared for shutdown before restarting.
 */
void SystemShutdownService::forceRestart(bool prepareAll)
{
    if (prepareAll)
        this->prepareAll();

    Serial.println("SystemShutdownService: restart...");
    restartAction();
}

/**
 * @brief Notifies all registered objects to prepare for an impending power loss.
 */
void SystemShutdownService::notifyPowerLoss()
{
    prepareAll();
}

/**
 * @brief Checks whether a restart is pending.
 */
bool SystemShutdownService::isPendingRestart() const
{
    return pendingOperation == Operation::Restart;
}

/**
 * @brief Processes pending graceful restart or shutdown requests.
 */
void SystemShutdownService::process()
{
    if (pendingOperation == Operation::None or !areAllReady())
        return;

    prepareAll();

    if (pendingOperation == Operation::Restart)
        restartAction();
    else
        shutdownAction();
}

/**
 * @brief Checks whether all registered objects are ready for shutdown.
 */
bool SystemShutdownService::areAllReady() const
{
    for (const auto* object : shutdownAwareObjects)
    {
        if(object) // Check if the pointer is not null
        {
            if (!object->isReadyForShutdown())
                return false;
        }
    }

    return true;
}

/**
 * @brief Prepares all registered objects for shutdown.
 */
void SystemShutdownService::prepareAll()
{
    for (auto* object : shutdownAwareObjects)
    {
        if (object) // Check if the pointer is not null
        {
            object->prepareForShutdown();
        }
    }
}