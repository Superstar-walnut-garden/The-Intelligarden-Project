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
            if(item->isLoggingEnabled())
            {
                int fileRotationCount = 0;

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

                    bool dataUpdated = false;
                    auto fileContents = storage->readFile(path);

                    JsonDocument doc;

                    // Initialize new files, but never overwrite corrupted files.
                    if (fileContents.empty())
                    {
                        doc.to<JsonArray>();
                    }
                    else if (deserializeJson(doc, fileContents) or not doc.is<JsonArray>())
                    {
                        // Preserve the corrupted file and try the next rotation.
                        ++fileRotationCount;
                        continue;
                    }

                    auto addNewLogEntry = [&dataUpdated, &doc](
                        const std::string& logData,
                        std::chrono::system_clock::time_point timestamp = std::chrono::system_clock::now())
                    {
                        JsonDocument nestedData;

                        if (deserializeJson(nestedData, logData))
                            nestedData.set(logData);

                        JsonObject entry = doc.add<JsonObject>();

                        entry["timestamp"] = std::chrono::system_clock::to_time_t(timestamp);
                        entry["localTime"] = LogUtils::formatTime(timestamp);
                        entry["date"] = LogUtils::formatDate(timestamp);
                        entry["data"].set(nestedData);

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
                            addNewLogEntry(item->getData());
                        }
                        else
                        {
                            const auto lastEntry =
                                entries[entries.size() - 1].as<JsonObjectConst>();

                            // Recover by appending if the last entry is malformed.
                            if (not lastEntry or not lastEntry["timestamp"].is<int64_t>())
                            {
                                addNewLogEntry(item->getData());
                            }
                            else
                            {
                                const auto lastTimestamp =
                                    std::chrono::system_clock::time_point{
                                        std::chrono::seconds{
                                            lastEntry["timestamp"].as<int64_t>()
                                        }
                                    };

                                const auto currentTimestamp = std::chrono::system_clock::now();
                                const auto interval = std::chrono::seconds{item->getInterval()};
                                const auto elapsed = currentTimestamp - lastTimestamp;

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
                                            addNewLogEntry(data);
                                    }
                                    else
                                    {
                                        addNewLogEntry(data);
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

                    break;

                } while (fileRotationCount < config.getMaxFileRotationCount());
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