#include "RuntimeVault.hpp"

/**
 * @brief Constructs a RuntimeVault instance with a unique scope name.
 *
 * @param uniqueScopeName Unique name for the scope to identify its NVS partition.
 */
RuntimeVault::RuntimeVault(std::string_view uniqueScopeName)
    : scopeName(uniqueScopeName), partitionLabel("nvs") { }

/**
 * @brief Stores a data string in NVS under the specified key.
 *
 * @param key The key under which to store the data.
 * @param data The data string to store.
 * @return true if the data was stored successfully, false otherwise.
 */
bool RuntimeVault::store(std::string_view key, std::string_view data)
{
    std::lock_guard<std::mutex> lock(mutex);
    const std::string keyString(key);
    const std::string dataString(data);

    if (!pref.begin(scopeName.c_str(), false, partitionLabel.data()))
        return false;

    const bool success = pref.putString(
        keyString.c_str(),
        dataString.c_str()
    ) > 0;

    pref.end();
    return success;
}

/**
 * @brief Recovers a data string from NVS for the specified key.
 *
 * @param key The key for which to recover the data.
 * @return An optional containing the recovered data string if successful, or std::nullopt if not found or on error.
 */
std::optional<std::string> RuntimeVault::recover(std::string_view key)
{
    std::lock_guard<std::mutex> lock(mutex);
    const std::string keyString(key);

    if (!pref.begin(scopeName.c_str(), true, partitionLabel.data()))
        return std::nullopt;

    std::optional<std::string> data;

    if (pref.isKey(keyString.c_str()))
    {
        const String value = pref.getString(keyString.c_str());
        data = std::string(value.c_str());
    }

    pref.end();
    return data;
}

/**
 * @brief Clears (removes) a data entry from NVS for the specified key.
 *
 * @param key The key for which to clear the data entry.
 * @return true if the data entry was cleared successfully, false otherwise.
 */
bool RuntimeVault::clear(std::string_view key)
{
    std::lock_guard<std::mutex> lock(mutex);
    const std::string keyString(key);

    if (!pref.begin(scopeName.c_str(), false, partitionLabel.data()))
        return false;

    const bool success = pref.remove(keyString.c_str());

    pref.end();
    return success;
}

/**
 * @brief Clears all data from NVS for the current scope.
 *
 * @return true if all data was cleared successfully, false otherwise.
 */
bool RuntimeVault::clearAll()
{
    std::lock_guard<std::mutex> lock(mutex);
    if (!pref.begin(scopeName.c_str(), false, partitionLabel.data()))
        return false;

    const bool success = pref.clear();

    pref.end();
    return success;
}

/**
 * @brief Collects garbage by removing obsolete keys from NVS that are not in the provided list of valid keys.
 *
 * @param validKeys A vector of valid keys that should be retained in NVS.
 * @return true if garbage collection was successful, false otherwise.
 */
bool RuntimeVault::collectGarbage(const std::vector<std::string>& validKeys)
{
    std::lock_guard<std::mutex> lock(mutex);

    std::vector<std::string> obsoleteKeys;

    auto iterator = nvs_entry_find(
        partitionLabel.data(),
        scopeName.c_str(),
        NVS_TYPE_ANY
    );

    while (iterator != nullptr)
    {
        nvs_entry_info_t info;
        nvs_entry_info(iterator, &info);

        const std::string_view key(info.key);

        const bool valid = std::any_of(
            validKeys.begin(),
            validKeys.end(),
            [&](const std::string& validKey)
            {
                return validKey == key;
            }
        );

        if (not valid)
            obsoleteKeys.emplace_back(key);

        iterator = nvs_entry_next(iterator);
    }

    if (obsoleteKeys.empty())
        return true;

    if (!pref.begin(scopeName.c_str(), false, partitionLabel.data()))
        return false;

    bool success = true;
    
    // debug start
    Serial.println("Valid keys:");
    for (const auto& key : validKeys)
        Serial.println(key.c_str());
    Serial.println("Obsolete keys:");
    for (const auto& key : obsoleteKeys)
        Serial.println(key.c_str());
    // debug end

    for (const auto& key : obsoleteKeys)
        success = pref.remove(key.c_str()) and success;

    pref.end();

    return success;
}

/**
 * @brief static mutex initialization
 * 
 */
std::mutex RuntimeVault::mutex;
