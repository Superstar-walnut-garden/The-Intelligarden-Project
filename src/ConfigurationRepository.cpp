
#include "ConfigurationRepository.hpp"

#include <LittleFS.h>

namespace
{
    constexpr char WifiSettingsPath[]            = "/wifi_settings.json";
    constexpr char HotspotSettingsPath[]         = "/hotspot_settings.json";
    constexpr char FirebaseSettingsPath[]        = "/firebase_settings.json";
    constexpr char SchedulerConfigsPath[]        = "/scheduler_configs.json";
    constexpr char GpioConfigsPath[]             = "/gpio_configs.json";
    constexpr char SignalRouterConfigsPath[]     = "/signal_router_configs.json";
    constexpr char DisplaySettingsPath[]         = "/display_settings.json";
    constexpr char ThermostatConfigsPath[]       = "/thermostat_configs.json";
    constexpr char FusionBusDeviceConfigsPath[]  = "/fusionbus_device_configs.json";
    constexpr char TimeSettingsPath[]             = "/time_settings.json";
    constexpr char LogDispatcherSettingsPath[]   = "/log_dispatcher_settings.json";
    constexpr char FusionBusSettingsPath[]        = "/fusionbus_settings.json";
    constexpr char SandFlushConfigsPath[]         = "/sandflush_configs.json";
    constexpr char SandFlushSettingsPath[]        = "/sandflush_settings.json";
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
    return storage.read(WifiSettingsPath);
}

/**
 * @brief Saves WiFi settings to internal storage.
 *
 * @param data Serialized settings.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveWifiSettings(std::string_view data)
{
    return storage.write(WifiSettingsPath, data);
}

/**
 * @brief Loads hotspot settings from internal storage.
 *
 * @return Serialized settings, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadHotspotSettings() const
{
    return storage.read(HotspotSettingsPath);
}

/**
 * @brief Saves hotspot settings to internal storage.
 *
 * @param data Serialized settings.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveHotspotSettings(std::string_view data)
{
    return storage.write(HotspotSettingsPath, data);
}

/**
 * @brief Loads Firebase settings from internal storage.
 *
 * @return Serialized settings, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadFirebaseSettings() const
{
    return storage.read(FirebaseSettingsPath);
}

/**
 * @brief Saves Firebase settings to internal storage.
 *
 * @param data Serialized settings.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveFirebaseSettings(std::string_view data)
{
    return storage.write(FirebaseSettingsPath, data);
}

/**
 * @brief Loads scheduler configurations from internal storage.
 *
 * @return Serialized configurations, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadSchedulerConfigs() const
{
    return storage.read(SchedulerConfigsPath);
}

/**
 * @brief Saves scheduler configurations to internal storage.
 *
 * @param data Serialized configurations.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveSchedulerConfigs(std::string_view data)
{
    return storage.write(SchedulerConfigsPath, data);
}

/**
 * @brief Loads GPIO configurations from internal storage.
 *
 * @return Serialized configurations, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadGpioConfigs() const
{
    return storage.read(GpioConfigsPath);
}

/**
 * @brief Saves GPIO configurations to internal storage.
 *
 * @param data Serialized configurations.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveGpioConfigs(std::string_view data)
{
    return storage.write(GpioConfigsPath, data);
}

/**
 * @brief Loads signal router configurations from internal storage.
 *
 * @return Serialized configurations, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadSignalRouterConfigs() const
{
    return storage.read(SignalRouterConfigsPath);
}

/**
 * @brief Saves signal router configurations to internal storage.
 *
 * @param data Serialized configurations.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveSignalRouterConfigs(std::string_view data)
{
    return storage.write(SignalRouterConfigsPath, data);
}

/**
 * @brief Loads display settings from internal storage.
 *
 * @return Serialized settings, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadDisplaySettings() const
{
    return storage.read(DisplaySettingsPath);
}

/**
 * @brief Saves display settings to internal storage.
 *
 * @param data Serialized settings.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveDisplaySettings(std::string_view data)
{
    return storage.write(DisplaySettingsPath, data);
}

/**
 * @brief Loads thermostat configurations from internal storage.
 *
 * @return Serialized configurations, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadThermostatConfigs() const
{
    return storage.read(ThermostatConfigsPath);
}

/**
 * @brief Saves thermostat configurations to internal storage.
 *
 * @param data Serialized configurations.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveThermostatConfigs(std::string_view data)
{
    return storage.write(ThermostatConfigsPath, data);
}

/**
 * @brief Loads paired FusionBus device configurations from internal storage.
 *
 * @return Serialized device configurations, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadFusionBusDeviceConfigs() const
{
    return storage.read(FusionBusDeviceConfigsPath);
}

/**
 * @brief Saves paired FusionBus device configurations to internal storage.
 *
 * @param data Serialized device configurations.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveFusionBusDeviceConfigs(std::string_view data)
{
    return storage.write(FusionBusDeviceConfigsPath, data);
}

/**
 * @brief Loads time settings from internal storage.
 *
 * @return Serialized settings, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadTimeSettings() const
{
    return storage.read(TimeSettingsPath);
}

/**
 * @brief Saves time settings to internal storage.
 *
 * @param data Serialized settings.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveTimeSettings(std::string_view data)
{
    return storage.write(TimeSettingsPath, data);
}

/**
 * @brief Loads log dispatcher settings from internal storage.
 *
 * @return Serialized settings, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadLogDispatcherSettings() const
{
    return storage.read(LogDispatcherSettingsPath);
}

/**
 * @brief Saves log dispatcher settings to internal storage.
 *
 * @param data Serialized settings.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveLogDispatcherSettings(std::string_view data)
{
    return storage.write(LogDispatcherSettingsPath, data);
}

/**
 * @brief Loads FusionBus settings from internal storage.
 *
 * @return Serialized settings, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadFusionBusSettings() const
{
    return storage.read(FusionBusSettingsPath);
}

/**
 * @brief Saves FusionBus settings to internal storage.
 *
 * @param data Serialized settings.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveFusionBusSettings(std::string_view data)
{
    return storage.write(FusionBusSettingsPath, data);
}

/**
 * @brief Loads SandFlush configurations from internal storage.
 *
 * @return Serialized configurations, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadSandFlushConfigs() const
{
    return storage.read(SandFlushConfigsPath);
}

/**
 * @brief Saves SandFlush configurations to internal storage.
 *
 * @param data Serialized configurations.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveSandFlushConfigs(std::string_view data)
{
    return storage.write(SandFlushConfigsPath, data);
}

/**
 * @brief Loads SandFlush settings from internal storage.
 *
 * @return Serialized settings, or std::nullopt if reading fails.
 */
std::optional<std::string> ConfigurationRepository::loadSandFlushSettings() const
{
    return storage.read(SandFlushSettingsPath);
}

/**
 * @brief Saves SandFlush settings to internal storage.
 *
 * @param data Serialized settings.
 * @return true if saved successfully or unchanged.
 */
bool ConfigurationRepository::saveSandFlushSettings(std::string_view data)
{
    return storage.write(SandFlushSettingsPath, data);
}
