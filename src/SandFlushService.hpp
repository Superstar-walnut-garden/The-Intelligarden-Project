#pragma once

#include "SandFlushList.hpp"
#include "Time.hpp"
#include "SystemTimeService.hpp"
#include <string>
#include <vector>
#include <iostream>
#include "IResourceController.hpp"
#include "ISignalCompatibleService.hpp"
#include "IResourcePersistenceService.hpp"
#include "ILoggableService.hpp"
#include "RuntimeVault.hpp"
#include "SystemShutdownAware.hpp"

class SandFlushService: public IResourceController<SandFlushItem>, public IResourcePersistenceService, public ISignalCompatibleService, public ILoggableService, public SystemShutdownAware
{
public:
    static SandFlushService* getInstance();

    std::string getName() const override { return "SandFlush"; }
    std::vector<ISignalCompatibleItem *> getSignalCompatibleItems() override;
    std::vector<ILoggableItem *> getLoggableItems() const override;
    void process();

    std::string getAll() const override;
    std::string get(uint64_t id) const override;
    void create(std::string json) override;
    void remove(uint64_t id) override;
    void update(uint64_t id, std::string json) override;

    void storeAll() override;
    void restoreAll() override;

private:
    SandFlushService();
    ~SandFlushService();
    SandFlushService(const SandFlushService&) = delete;
    SandFlushService& operator=(const SandFlushService&) = delete;
    void broadcastItem(SandFlushItem *item);
    void invokeRuntimeVaultGarbageCollector();
    bool isReadyForShutdown() const override;
    void prepareForShutdown() override;

    static SandFlushService* instance;
    mutable SandFlushList list;
    RuntimeVault runtimeVault;
    bool areAnyItemsInBackwashState;
};
