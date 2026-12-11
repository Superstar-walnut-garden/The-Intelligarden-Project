#pragma once

#include "SystemShutdownAware.hpp"

#include <functional>
#include <vector>

class SystemShutdownService
{
public:
    SystemShutdownService(
        std::function<void()> restartAction,
        std::function<void()> shutdownAction
    );

    void registerShutdownAwareObject(SystemShutdownAware& shutdownAware);

    void requestRestart();
    void requestShutdown();

    void forceRestart(bool prepareAll = true);
    void notifyPowerLoss();

    bool isPendingRestart() const;

    void process();

private:
    std::vector<SystemShutdownAware*> shutdownAwareObjects;

    std::function<void()> restartAction;
    std::function<void()> shutdownAction;

    enum class Operation 
    { 
        None, 
        Restart, 
        Shutdown 
    };
    Operation pendingOperation = Operation::None;

    bool areAllReady() const;
    void prepareAll();
};