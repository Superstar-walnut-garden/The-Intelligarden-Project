
#pragma once

#include <FS.h>
#include <optional>
#include <string>
#include <string_view>

class InternalFileStorage
{
public:
    explicit InternalFileStorage(fs::FS& filesystem);

    std::optional<std::string> read(std::string_view path) const;
    bool write(std::string_view path, std::string_view data);
    bool exists(std::string_view path) const;
    bool remove(std::string_view path);

private:
    fs::FS& filesystem;
};
