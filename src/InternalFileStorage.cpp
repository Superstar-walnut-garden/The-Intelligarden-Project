
#include "InternalFileStorage.hpp"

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
    const std::string filePath(path);
    File file = filesystem.open(filePath.c_str(), FILE_READ);

    if (!file or file.isDirectory())
        return std::nullopt;

    const size_t fileSize = file.size();
    std::string data(fileSize, '\0');

    if (fileSize > 0)
    {
        const size_t bytesRead = file.read(
            reinterpret_cast<uint8_t*>(data.data()),
            fileSize
        );

        if (bytesRead != fileSize)
        {
            file.close();
            return std::nullopt;
        }
    }

    file.close();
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

    if (existingData and std::string_view(existingData.value()) == data)
        return true;

    const std::string filePath(path);
    File file = filesystem.open(filePath.c_str(), FILE_WRITE, true);

    if (!file or file.isDirectory())
        return false;

    const size_t bytesWritten = data.empty()
        ? 0
        : file.write(
            reinterpret_cast<const uint8_t*>(data.data()),
            data.size()
        );

    file.flush();
    file.close();

    return bytesWritten == data.size();
}

/**
 * @brief Checks whether a file exists.
 *
 * @param path Path to the file.
 * @return true if the file exists, otherwise false.
 */
bool InternalFileStorage::exists(std::string_view path) const
{
    const std::string filePath(path);
    return filesystem.exists(filePath.c_str());
}

/**
 * @brief Removes a file.
 *
 * Treats a nonexistent file as successfully removed.
 *
 * @param path Path to the file.
 * @return true if the file was removed or did not exist.
 */
bool InternalFileStorage::remove(std::string_view path)
{
    const std::string filePath(path);

    if (!filesystem.exists(filePath.c_str()))
        return true;

    return filesystem.remove(filePath.c_str());
}
