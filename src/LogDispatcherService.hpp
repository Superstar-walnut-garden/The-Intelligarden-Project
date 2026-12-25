#pragma once
#include "ILoggableService.hpp"
#include "ILoggableItem.hpp"
#include "IExternalStorage.hpp"
#include "IConfigController.hpp"
#include "IResourcePersistenceService.hpp"
#include "LogDispatcherConfig.hpp"
#include <vector>


class LogDispatcherService: 
    public IConfigController<LogDispatcherConfig>, 
    public IResourcePersistenceService
{
public:
    static LogDispatcherService* getInstance();
    void attachLoggableService(ILoggableService* service);
    void loop();

    std::string get(std::string path); // the path-based get is supported and should be manually added as api endpoint.

private:
    LogDispatcherService();
    bool isStorageFull();
    void determineStatus();
    std::optional<std::string> findSuitablePath(ILoggableService *service, ILoggableItem *item);
    bool isLogIntervalElapsed(const std::chrono::system_clock::time_point lastTimestamp, const std::uint64_t interval);

    std::string getConfig() override;
    void updateConfig(LogDispatcherConfig config) override;

    void storeAll() override;
    void restoreAll() override;

    static LogDispatcherService* instance;
    std::vector<ILoggableService*> loggableServices;
    IExternalStorage* storage;
    LogDispatcherConfig config;
};