
#pragma once

#include <Preferences.h>
#include <nvs.h>

#include <algorithm>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

class RuntimeVault
{
public:
    RuntimeVault(std::string_view uniqueScopeName);

    bool store(std::string_view key, std::string_view data);
    std::optional<std::string> recover(std::string_view key);
    bool clear(std::string_view key);
    bool clearAll();
    bool collectGarbage(const std::vector<std::string>& validKeys);

private:
    std::string scopeName;
    const std::string_view partitionLabel;
    Preferences pref;
    static std::mutex mutex; // Mutex to ensure thread safety for NVS operations across all instances
};
