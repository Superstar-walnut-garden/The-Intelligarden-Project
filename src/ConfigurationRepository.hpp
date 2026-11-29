
#pragma once

#include "InternalFileStorage.hpp"

#include <optional>
#include <string>
#include <string_view>

/**
 * @brief Provides centralized access to application configuration files.
 *
 * ConfigurationRepository manages loading and saving application settings
 * and configuration collections through an internal filesystem backend.
 *
 * This class follows the Singleton pattern.
 */
class ConfigurationRepository
{
public:
    static ConfigurationRepository* getInstance();

    ConfigurationRepository(const ConfigurationRepository&) = delete;
    ConfigurationRepository& operator=(const ConfigurationRepository&) = delete;

    std::optional<std::string> loadWifiSettings() const;
    bool saveWifiSettings(std::string_view data);

    std::optional<std::string> loadHotspotSettings() const;
    bool saveHotspotSettings(std::string_view data);

    std::optional<std::string> loadFirebaseSettings() const;
    bool saveFirebaseSettings(std::string_view data);

    std::optional<std::string> loadSchedulerConfigs() const;
    bool saveSchedulerConfigs(std::string_view data);

    std::optional<std::string> loadGpioConfigs() const;
    bool saveGpioConfigs(std::string_view data);

    std::optional<std::string> loadSignalRouterConfigs() const;
    bool saveSignalRouterConfigs(std::string_view data);

    std::optional<std::string> loadDisplaySettings() const;
    bool saveDisplaySettings(std::string_view data);

    std::optional<std::string> loadThermostatConfigs() const;
    bool saveThermostatConfigs(std::string_view data);

    std::optional<std::string> loadFusionBusDeviceConfigs() const;
    bool saveFusionBusDeviceConfigs(std::string_view data);

    std::optional<std::string> loadTimeSettings() const;
    bool saveTimeSettings(std::string_view data);

    std::optional<std::string> loadLogDispatcherSettings() const;
    bool saveLogDispatcherSettings(std::string_view data);

    std::optional<std::string> loadFusionBusSettings() const;
    bool saveFusionBusSettings(std::string_view data);

    std::optional<std::string> loadSandFlushConfigs() const;
    bool saveSandFlushConfigs(std::string_view data);

    std::optional<std::string> loadSandFlushSettings() const;
    bool saveSandFlushSettings(std::string_view data);

private:
    ConfigurationRepository();
    static ConfigurationRepository* instance;

    InternalFileStorage storage;
};
