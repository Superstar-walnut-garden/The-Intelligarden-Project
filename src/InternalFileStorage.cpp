
#include "InternalFileStorage.hpp"
#include <fstream>
#include <iterator>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#include <string>
#include <string_view>
#include <filesystem>

/**
 * @brief Constructs an InternalFileStorage instance.
 *
 * @param filesystem Filesystem backend to use, such as SPIFFS or LittleFS.
 */
InternalFileStorage::InternalFileStorage(fs::FS& filesystem)
    : filesystem(filesystem)
{
}

/**
 * @brief Reads the complete contents of a file.
 *
 * @param path Path to the file.
 * @return File contents, or std::nullopt if the file cannot be read.
 */
std::optional<std::string> InternalFileStorage::read(std::string_view path) const
{
    std::ifstream file(("/littlefs" + std::string(path)), std::ios::binary);

    if (not file)
        return std::nullopt;

    std::string data
    {
        std::istreambuf_iterator<char>{file},
        std::istreambuf_iterator<char>{}
    };

    if (file.bad())
        return std::nullopt;

    return data;
}

/**
 * @brief Writes data to a file.
 *
 * Creates the file if it does not exist and skips writing if the contents are unchanged.
 *
 * @param path Path to the file.
 * @param data Data to write.
 * @return true if the data was written successfully or was unchanged.
 */
bool InternalFileStorage::write(std::string_view path, std::string_view data)
{
    const auto existingData = read(path);

    if (existingData and *existingData == data)
        return true;

    std::ofstream file(
        std::string("/littlefs") + std::string(path),
        std::ios::binary | std::ios::trunc
    );

    if (not file)
        return false;

    file.write(data.data(), static_cast<std::streamsize>(data.size()));
    file.flush();

    return file.good();
}

/**
 * @brief Checks whether a file exists.
 *
 * @param path Path to the file.
 * @return true if the file exists, otherwise false.
 */
bool InternalFileStorage::exists(std::string_view path) const
{
    return std::filesystem::exists(std::string("/littlefs") + std::string(path));
}

/**
 * @brief Removes a file.
 *
 * Treats a nonexistent file as successfully removed.
 *
 * @param path Path to the file.
 * @return true if the file was removed or did not exist.
 */
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <string>
#include <string_view>

bool InternalFileStorage::remove(std::string_view path)
{
    if (path.empty() or path.front() != '/' or path == "/")
        return false;

    std::string target(path);

    while (target.size() > 1 and target.back() == '/')
        target.pop_back();

    struct stat info;

    if (stat(target.c_str(), &info) != 0)
        return false;

    if (not S_ISDIR(info.st_mode))
        return unlink(target.c_str()) == 0;

    const auto separator = target.find_last_of('/');
    const std::string parent =
        separator == 0 ? "/" : target.substr(0, separator);

    struct stat parentInfo;

    if (stat(parent.c_str(), &parentInfo) != 0 or
        info.st_dev != parentInfo.st_dev)
        return false;

    DIR* directory = opendir(target.c_str());

    if (not directory)
        return false;

    bool success = true;

    while (true)
    {
        errno = 0;
        dirent* entry = readdir(directory);

        if (not entry)
        {
            if (errno != 0)
                success = false;

            break;
        }

        if (std::strcmp(entry->d_name, ".") == 0 or
            std::strcmp(entry->d_name, "..") == 0)
            continue;

        if (not remove(target + "/" + entry->d_name))
            success = false;
    }

    if (closedir(directory) != 0)
        success = false;

    return success and rmdir(target.c_str()) == 0;
}
