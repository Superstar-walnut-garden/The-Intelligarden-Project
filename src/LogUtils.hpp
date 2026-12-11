#pragma once

#include <string>
#include <cstdint>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <chrono>

class LogUtils
{
public:
    static std::string buildPath(std::string subsystem, std::string itemName, uint64_t itemId, int index = 0)
    {
        std::string id = std::to_string(itemId);
        std::string currentDate = formatDate();
        if(itemId > 65535) // if larger than 16bits
            id = encode64BitNumberToBase62(itemId); // encode to base62 to shorten the string length (for ds18b20 temp sensor addresses)
        if(itemName.empty())
            itemName = "untitled";
        
        // sanitize item name from unexpected characters
        std::replace_if(itemName.begin(), itemName.end(), [](unsigned char c) 
        {
            return c < 32 or c == '/' or c == '\\' or c == ':' or c == '*' or
                c == '?' or c == '"' or c == '<' or c == '>' or c == '|';
        }, '-');

        std::replace(itemName.begin(), itemName.end(), ' ', '-');

        if (itemName == "." or itemName == "..")
            itemName.insert(itemName.begin(), '_');

        return subsystem + "/" + itemName + "-id_" + id + "/" + currentDate + "/" + std::to_string(index) + ".json";
    }

    static std::string formatTime(const std::chrono::system_clock::time_point timestamp = std::chrono::system_clock::now())
    {
        const std::time_t time = std::chrono::system_clock::to_time_t(timestamp);

        std::tm localTime{};
        localtime_r(&time, &localTime);

        std::ostringstream stream;
        stream << std::put_time(&localTime, "%H:%M:%S");

        return stream.str();
    }

    static std::string formatDate(const std::chrono::system_clock::time_point timestamp = std::chrono::system_clock::now())
    {
        const std::time_t time = std::chrono::system_clock::to_time_t(timestamp);

        std::tm localTime{};
        localtime_r(&time, &localTime);

        std::ostringstream stream;
        stream << std::put_time(&localTime, "%Y/%m/%d");

        return stream.str();
    }


private:
    static std::string encode64BitNumberToBase62(uint64_t num) 
    {
        const std::string BASE62 = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

        // Apply the same bitmask: shift right 8 bits, then mask to 48 bits 
        // because ds18b20 temp sensor addresses differ only in their middle 48 bits
        uint64_t masked = (num >> 8) & ((1ULL << 48) - 1);

        std::string base62String;
        do 
        {
            uint64_t remainder = masked % 62;
            base62String = BASE62[remainder] + base62String;
            masked /= 62;
        } while (masked > 0);

        return base62String;
    }
};