#include "LogDispatcherService.hpp"
#include "SpiMicroSd.hpp"
#include "LogUtils.hpp"
#include <Arduino.h>
#include <ArduinoJson.h>
#include "ConfigurationRepository.hpp"
#include <functional>
#include "JsonUtils.hpp"

/**
 * @brief static member initialization
 */
LogDispatcherService* LogDispatcherService::instance = nullptr;

/**
 * @brief Get the singleton instance of the LogDispatcherService.
 * 
 * @return LogDispatcherService* Pointer to the singleton instance.
 */
LogDispatcherService* LogDispatcherService::getInstance()
{
    if (!instance)
    {
        instance = new LogDispatcherService();
    }
    return instance;
}

/**
 * @brief Constructor for LogDispatcherService.
 * 
 */
LogDispatcherService::LogDispatcherService(): storage(SpiMicroSd::getInstance())
{
    restoreAll();
    determineStatus();
}

/**
 * @brief Attach a loggable service to the dispatcher.
 * 
 * @param service Pointer to the loggable service to attach.
 */
void LogDispatcherService::attachLoggableService(ILoggableService* service)
{
    loggableServices.push_back(service);
}

/**
 * @brief Main loop of the LogDispatcherService.
 * 
 * This function iterates through all attached loggable services and processes their loggable items.
 */

void LogDispatcherService::loop()
{
    determineStatus();

    if (config.getStatus() != LogDispatcherStatus::Running)
        return;

    for (const auto& service : loggableServices)
    {
        auto items = service->getLoggableItems();

        for (const auto& item : items)
        {
            auto now = std::chrono::system_clock::now();
            if (item->isLoggingEnabled())
            {
                // Skip item if logging is not needed (runtime optimization).
                if (item->logOnlyOnRequest())
                {
                    if (not item->hasPendingLogRequest())
                        continue;
                }
                else if (const auto cache = item->getLastLogCache()) // if has cache
                {
                    if (not isLogIntervalElapsed(cache->timestamp, item->getInterval()) and
                        (not item->logOnlyOnChange() or cache->data == item->getData()))
                        continue;
                }

                if(auto optPath = findSuitablePath(service, item)) // if a suitable path found (with file size and file rotation count are within the limit)
                {
                    auto path = optPath.value();
                    bool dataUpdated = false;
                    auto fileContents = storage->readFile(path);

                    JsonDocument doc;

                    if (fileContents.empty())
                        doc.to<JsonArray>();
                    else if (deserializeJson(doc, fileContents) or !doc.is<JsonArray>())
                    {
                        continue; // skip logging item
                    }

                    auto addNewLogEntry = [&dataUpdated, &doc, &item](
                        const std::string& logData,
                        std::chrono::system_clock::time_point timestamp)
                    {
                        JsonDocument nestedData;

                        if (deserializeJson(nestedData, logData))
                            nestedData.set(logData);

                        JsonObject entry = doc.add<JsonObject>();

                        entry["timestamp"] = std::chrono::system_clock::to_time_t(timestamp);
                        entry["localTime"] = LogUtils::formatTime(timestamp);
                        entry["date"] = LogUtils::formatDate(timestamp);
                        entry["data"].set(nestedData);
                        item->setLastLogCache(ILoggableItem::Cache{.data = logData, .timestamp = timestamp}); // cache last log data
                        
                        dataUpdated = true;
                    };

                    if (item->logOnlyOnRequest())
                    {
                        if (auto request = item->takeLogRequest())
                            addNewLogEntry(request->data, request->timestamp);
                    }
                    else
                    {
                        auto entries = doc.as<JsonArrayConst>();

                        if (entries.size() == 0)
                        {
                            addNewLogEntry(item->getData(), now);
                        }
                        else
                        {
                            const auto lastEntry =
                                entries[entries.size() - 1].as<JsonObjectConst>();

                            // Recover by appending if the last entry is malformed.
                            if (not lastEntry or not lastEntry["timestamp"].is<int64_t>())
                            {
                                addNewLogEntry(item->getData(), now);
                            }
                            else
                            {
                                const auto lastTimestamp = std::chrono::system_clock::time_point{std::chrono::seconds(lastEntry["timestamp"].as<int64_t>())};
                                const auto interval = std::chrono::seconds(item->getInterval());
                                const auto elapsed = now - lastTimestamp;

                                if (elapsed >= interval)
                                {
                                    const auto data = item->getData();

                                    if (item->logOnlyOnChange())
                                    {
                                        // Normalize both JSON and non-JSON payloads.
                                        JsonDocument newData;

                                        if (deserializeJson(newData, data))
                                            newData.set(data);

                                        if (lastEntry["data"] != newData.as<JsonVariantConst>())
                                            addNewLogEntry(data, now);
                                    }
                                    else
                                    {
                                        addNewLogEntry(data, now);
                                    }
                                }
                            }
                        }
                    }

                    if (dataUpdated)
                    {
                        serializeJson(doc, fileContents);
                        storage->writeFile(path, fileContents);
                    }
                }
            }
        }
    }
}

/**
 * @brief Get the current configuration as a JSON string.
 * 
 * @return std::string JSON string representation of the current configuration.
 */
std::string LogDispatcherService::getConfig()
{
    return config.toJson();
}

/**
 * @brief Update the configuration from a LogDispatcherConfig object.
 * 
 * @param config The new configuration to set.
 */
void LogDispatcherService::updateConfig(LogDispatcherConfig config)
{
    config.setStatus(this->config.getStatus()); // preserve current status
    this->config = config;
    storeAll(); // save updated config to storage
}

/**
 * @brief Store the current configuration to persistent storage.
 * 
 */
void LogDispatcherService::storeAll()
{
    ConfigurationRepository::getInstance()->saveLogDispatcherSettings(config.toJson());
}

/**
 * @brief Restore the configuration from persistent storage.
 * 
 */
void LogDispatcherService::restoreAll()
{
    config.populateFromJson(ConfigurationRepository::getInstance()->loadLogDispatcherSettings().value_or("{}"));
}

/**
 * @brief Check if the storage is full based on the configured maximum file size.
 * 
 * @return true If the storage is considered full (less than 2 full-sized(max log file size) files), false otherwise.
 */
bool LogDispatcherService::isStorageFull()
{
    return storage->getRemainingCapacity() < (config.getMaxFileSizeBytes() * 2);
}

/**
 * @brief Determine and update the current status of the LogDispatcherService.
 * 
 */
void LogDispatcherService::determineStatus()
{
    if(!storage->isReady())
        config.setStatus(LogDispatcherStatus::StorageNotReadyError);
    else if(isStorageFull())
        config.setStatus(LogDispatcherStatus::StorageFullError);
    else if(!config.isEnabled())
        config.setStatus(LogDispatcherStatus::Idle);
    else
        config.setStatus(LogDispatcherStatus::Running);
}

/**
 * @brief Find an existing or available log file path for a service and item.
 *
 * Builds the log path from the configured base path and the service/item names and ID.
 * The method checks rotations in ascending order, skipping older files that have a
 * subsequent rotation and advancing to the next rotation when the current file has
 * reached the configured maximum size. The first suitable path is returned, or
 * std::nullopt if no available path can be found.
 *
 * @param service Pointer to the loggable service that owns the log entry.
 * @param item Pointer to the item within the service for which a log path is needed.
 * @return The suitable log file path, or std::nullopt if none is available.
 */
std::optional<std::string> LogDispatcherService::findSuitablePath(ILoggableService *service, ILoggableItem *item)
{
    int fileRotationCount = 0;
    std::optional<std::string> suitablePath = std::nullopt;
    do
    {
        const auto path = config.getBasePath() + "/" +
            LogUtils::buildPath(service->getName(), item->getName(), item->getId(), fileRotationCount);

        const auto nextPath = config.getBasePath() + "/" +
            LogUtils::buildPath(service->getName(), item->getName(), item->getId(), fileRotationCount + 1);

        // Skip older rotations and move to the latest one.
        if (storage->fileExists(nextPath))
        {
            ++fileRotationCount;
            continue;
        }

        // Move to the next rotation if the current file is full.
        if (storage->getFileSize(path) >= config.getMaxFileSizeBytes())
        {
            ++fileRotationCount;
            continue;
        }

        auto fileContents = storage->readFile(path);
        JsonDocument doc;

        // Initialize new files, but never overwrite corrupted files.
        if (fileContents.empty())
        {
            doc.to<JsonArray>();
        }
        else if (deserializeJson(doc, fileContents) or !doc.is<JsonArray>())
        {
            // Preserve the corrupted file and try the next rotation.
            ++fileRotationCount;
            continue;
        }
        suitablePath = path;
        break;

    } while (fileRotationCount < config.getMaxFileRotationCount());
    return suitablePath;
}

/**
 * Determines whether the configured logging interval has elapsed since the
 * supplied timestamp.
 *
 * @param lastTimestamp The time at which the previous log operation occurred.
 * @param interval      The minimum number of seconds required between log operations.
 * @return true if the logging interval has elapsed, false otherwise.
 */
bool LogDispatcherService::isLogIntervalElapsed(const std::chrono::system_clock::time_point lastTimestamp, const std::uint64_t interval)
{
    return (lastTimestamp + std::chrono::seconds(interval) <= std::chrono::system_clock::now());
}