
#include "ConfigurationRepository.hpp"

#include <LittleFS.h>

namespace
{
    constexpr char wifiSettingsPath[]            = "/cfg/wifi_settings.json";
    constexpr char hotspotSettingsPath[]         = "/cfg/hotspot_settings.json";
    constexpr char firebaseSettingsPath[]        = "/cfg/firebase_settings.json";
    constexpr char schedulerConfigsPath[]        = "/cfg/scheduler_configs.json";
    constexpr char gpioConfigsPath[]             = "/cfg/gpio_configs.json";
    constexpr char signalRouterConfigsPath[]     = "/cfg/signal_router_configs.json";
    constexpr char displaySettingsPath[]         = "/cfg/display_settings.json";
    constexpr char thermostatConfigsPath[]       = "/cfg/thermostat_configs.json";
    constexpr char fusionBusDeviceConfigsPath[]  = "/cfg/fusionbus_device_configs.json";
    constexpr char timeSettingsPath[]             = "/cfg/time_settings.json";
    constexpr char logDispatcherSettingsPath[]   = "/cfg/log_dispatcher_settings.json";
    constexpr char fusionBusSettingsPath[]        = "/cfg/fusionbus_settings.json";
    constexpr char sandFlushConfigsPath[]         = "/cfg/sandflush_configs.json";
    constexpr char sandFlushSettingsPath[]        = "/cfg/sandflush_settings.json";
}

/**
 * @brief Constructs the configuration repository.
 *
 * @details Initializes the internal storage backend using LittleFS or SPIFFS.
 * LittleFS or SPIFFS must be mounted before accessing the repository.
 */
ConfigurationRepository::ConfigurationRepository()
    : storage(LittleFS) { }

/**
 * @brief Singleton instance
 * 
 */
ConfigurationRepository* ConfigurationRepository::instance = nullptr;

/**
 * @brief Returns the singleton instance.
 *
 * @details The instance is initialized on its first call.
 *
 * @return pointer to the singleton instancee.
 */
ConfigurationRepository* ConfigurationRepository::getInstance()
{
    if (!instance)
        instance = new ConfigurationRepository();
    return instance;
}

/**
 * @brief Loads WiFi settings from internal storage.
 *
 * @return Serialized settings, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadWifiSettings() const
{
    return storage.read(wifiSettingsPath);
}

/**
 * @brief Saves WiFi settings to internal storage.
 *
 * @param data Serialized settings.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveWifiSettings(std::string_view data)
{
    return storage.write(wifiSettingsPath, data);
}

/**
 * @brief Loads hotspot settings from internal storage.
 *
 * @return Serialized settings, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadHotspotSettings() const
{
    return storage.read(hotspotSettingsPath);
}

/**
 * @brief Saves hotspot settings to internal storage.
 *
 * @param data Serialized settings.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveHotspotSettings(std::string_view data)
{
    return storage.write(hotspotSettingsPath, data);
}

/**
 * @brief Loads Firebase settings from internal storage.
 *
 * @return Serialized settings, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadFirebaseSettings() const
{
    return storage.read(firebaseSettingsPath);
}

/**
 * @brief Saves Firebase settings to internal storage.
 *
 * @param data Serialized settings.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveFirebaseSettings(std::string_view data)
{
    return storage.write(firebaseSettingsPath, data);
}

/**
 * @brief Loads scheduler configurations from internal storage.
 *
 * @return Serialized configurations, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadSchedulerConfigs() const
{
    return storage.read(schedulerConfigsPath);
}

/**
 * @brief Saves scheduler configurations to internal storage.
 *
 * @param data Serialized configurations.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveSchedulerConfigs(std::string_view data)
{
    return storage.write(schedulerConfigsPath, data);
}

/**
 * @brief Loads GPIO configurations from internal storage.
 *
 * @return Serialized configurations, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadGpioConfigs() const
{
    return storage.read(gpioConfigsPath);
}

/**
 * @brief Saves GPIO configurations to internal storage.
 *
 * @param data Serialized configurations.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveGpioConfigs(std::string_view data)
{
    return storage.write(gpioConfigsPath, data);
}

/**
 * @brief Loads signal router configurations from internal storage.
 *
 * @return Serialized configurations, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadSignalRouterConfigs() const
{
    return storage.read(signalRouterConfigsPath);
}

/**
 * @brief Saves signal router configurations to internal storage.
 *
 * @param data Serialized configurations.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveSignalRouterConfigs(std::string_view data)
{
    return storage.write(signalRouterConfigsPath, data);
}

/**
 * @brief Loads display settings from internal storage.
 *
 * @return Serialized settings, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadDisplaySettings() const
{
    return storage.read(displaySettingsPath);
}

/**
 * @brief Saves display settings to internal storage.
 *
 * @param data Serialized settings.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveDisplaySettings(std::string_view data)
{
    return storage.write(displaySettingsPath, data);
}

/**
 * @brief Loads thermostat configurations from internal storage.
 *
 * @return Serialized configurations, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadThermostatConfigs() const
{
    return storage.read(thermostatConfigsPath);
}

/**
 * @brief Saves thermostat configurations to internal storage.
 *
 * @param data Serialized configurations.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveThermostatConfigs(std::string_view data)
{
    return storage.write(thermostatConfigsPath, data);
}

/**
 * @brief Loads paired FusionBus device configurations from internal storage.
 *
 * @return Serialized device configurations, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadFusionBusDeviceConfigs() const
{
    return storage.read(fusionBusDeviceConfigsPath);
}

/**
 * @brief Saves paired FusionBus device configurations to internal storage.
 *
 * @param data Serialized device configurations.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveFusionBusDeviceConfigs(std::string_view data)
{
    return storage.write(fusionBusDeviceConfigsPath, data);
}

/**
 * @brief Loads time settings from internal storage.
 *
 * @return Serialized settings, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadTimeSettings() const
{
    return storage.read(timeSettingsPath);
}

/**
 * @brief Saves time settings to internal storage.
 *
 * @param data Serialized settings.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveTimeSettings(std::string_view data)
{
    return storage.write(timeSettingsPath, data);
}

/**
 * @brief Loads log dispatcher settings from internal storage.
 *
 * @return Serialized settings, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadLogDispatcherSettings() const
{
    return storage.read(logDispatcherSettingsPath);
}

/**
 * @brief Saves log dispatcher settings to internal storage.
 *
 * @param data Serialized settings.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveLogDispatcherSettings(std::string_view data)
{
    return storage.write(logDispatcherSettingsPath, data);
}

/**
 * @brief Loads FusionBus settings from internal storage.
 *
 * @return Serialized settings, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadFusionBusSettings() const
{
    return storage.read(fusionBusSettingsPath);
}

/**
 * @brief Saves FusionBus settings to internal storage.
 *
 * @param data Serialized settings.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveFusionBusSettings(std::string_view data)
{
    return storage.write(fusionBusSettingsPath, data);
}

/**
 * @brief Loads SandFlush configurations from internal storage.
 *
 * @return Serialized configurations, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadSandFlushConfigs() const
{
    return storage.read(sandFlushConfigsPath);
}

/**
 * @brief Saves SandFlush configurations to internal storage.
 *
 * @param data Serialized configurations.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveSandFlushConfigs(std::string_view data)
{
    return storage.write(sandFlushConfigsPath, data);
}

/**
 * @brief Loads SandFlush settings from internal storage.
 *
 * @return Serialized settings, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadSandFlushSettings() const
{
    return storage.read(sandFlushSettingsPath);
}

/**
 * @brief Saves SandFlush settings to internal storage.
 *
 * @param data Serialized settings.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveSandFlushSettings(std::string_view data)
{
    return storage.write(sandFlushSettingsPath, data);
}
