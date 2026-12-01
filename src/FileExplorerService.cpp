#include "FileExplorerService.hpp"

/**
 * @brief static member initialization
 * 
 */
FileExplorerService* FileExplorerService::instance = nullptr;

/**
 * @brief Get the singleton instance of the FileExplorerService.
 * 
 * @return FileExplorerService* Pointer to the singleton instance.
 */
FileExplorerService* FileExplorerService::getInstance()
{
    if (!instance)
    {
        instance = new FileExplorerService();
    }
    return instance;
}

/**
 * @brief Construct a new FileExplorerService object.
 * 
 */
FileExplorerService::FileExplorerService(): storage(SpiMicroSd::getInstance())
{
}

/**
 * @brief Get file or directory information based on the provided path.
 * 
 * @param path The path to the file or directory.
 * @return std::string JSON string representation of the file or directory information.
 */

std::string FileExplorerService::get(std::string path)
{
    // auto lockedFs = storage->lockFS();
    auto& filesystem = storage->getFS();

    if (path.size() > 1 and path.back() == '/')
        path.pop_back();

    File file = filesystem.open(path.c_str(), FILE_READ);

    if (!file)
    {
        JsonDocument doc;
        doc["path"] = path;
        doc["error"] = "Failed to open path";

        std::string result;
        serializeJson(doc, result);
        return result;
    }

    if (!file.isDirectory())
    {
        std::string content;
        content.reserve(file.size());

        char buffer[256];

        while (file.available())
        {
            const size_t bytesRead = file.read(
                reinterpret_cast<uint8_t*>(buffer),
                sizeof(buffer)
            );

            if (bytesRead == 0)
                break;

            content.append(buffer, bytesRead);
        }

        file.close();
        return content;
    }

    JsonDocument doc;
    JsonObject root = doc.to<JsonObject>();

    root["path"] = path;
    root["isDirectory"] = true;

    JsonArray entries = root["entries"].to<JsonArray>();

    File entry;

    while (entry = file.openNextFile())
    {
        JsonObject item = entries.add<JsonObject>();

        std::string name = entry.name();
        const auto separator = name.find_last_of('/');

        if (separator != std::string::npos)
            name = name.substr(separator + 1);

        std::string entryPath = path;

        if (entryPath != "/")
            entryPath += '/';

        entryPath += name;

        item["name"] = name;
        item["path"] = entryPath;
        item["isDirectory"] = entry.isDirectory();
        item["size"] = entry.size();

        entry.close();
    }

    file.close();

    std::string result;
    serializeJson(doc, result);

    return result;
}


/**
 * @brief Get the list of files and directories in JSON format.
 * 
 * @return std::string JSON string representation of the list of files and directories.
 */
std::string FileExplorerService::getAll()
{
    return "[]";
};