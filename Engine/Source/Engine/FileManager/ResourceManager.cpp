#include <Engine/FileManager/ResourceManager.hpp>
#include <Engine/System/Logger.hpp>
#include <fstream>
#include <iostream>

fs::path ResourceManager::CreateFile(fs::path path) {
    if (path.is_relative())
        path = projectPath / path;
    
    if (path.has_parent_path() && !fs::exists(path.parent_path()))
        fs::create_directories(path.parent_path());

    if (fs::exists(path))
        return path;

    std::ofstream file(path);

    if (!file.is_open())
        return "";

    file.close();

    return path;
}

bool ResourceManager::DeleteFile(fs::path path) {
    if (path.is_relative())
        path = projectPath / path;

    return fs::remove(path);
}

bool ResourceManager::CopyFile(fs::path source, fs::path destination) {
    if (source.is_relative())
        source = projectPath / source;

    if (destination.is_relative())
        destination = projectPath / destination;

    if (!fs::exists(source))
        return false;

    if (destination.has_parent_path() && !fs::exists(destination.parent_path())) {
        fs::create_directories(destination.parent_path());
    }

    return fs::copy_file(source, destination, fs::copy_options::overwrite_existing);
}

bool ResourceManager::CopyDirectory(fs::path source, fs::path destination)
{
    if (source.is_relative())
        source = projectPath / source;

    if (destination.is_relative())
        destination = projectPath / destination;

    if (!fs::exists(source))
        return false;

    if (destination.has_parent_path() && !fs::exists(destination.parent_path())) {
        fs::create_directories(destination.parent_path());
    }

    fs::copy(source, destination);

    return true;
}

bool ResourceManager::CopyDirectoryRecursive(fs::path source, fs::path destination)
{
    if (source.is_relative())
        source = projectPath / source;

    if (destination.is_relative())
        destination = projectPath / destination;

    if (!fs::exists(source))
        return false;

    if (destination.has_parent_path() && !fs::exists(destination.parent_path())) {
        fs::create_directories(destination.parent_path());
    }

    fs::copy(source, destination, fs::copy_options::recursive);
 
    return true;
}

bool ResourceManager::MoveFile(fs::path source, fs::path destination) {
    if (source.is_relative())
        source = projectPath / source;

    if (destination.is_relative())
        destination = projectPath / destination;

    if (!fs::exists(source))
        return false;

    if (destination.has_parent_path() && !fs::exists(destination.parent_path())) {
        fs::create_directories(destination.parent_path());
    }

    fs::rename(source, destination);
    return true;
}

bool ResourceManager::RenameFile(fs::path const& oldName, fs::path const& newName)
{
    return ResourceManager::MoveFile(oldName, newName);
}

bool ResourceManager::WriteTextToFile(fs::path path, const std::string_view& text, std::ios_base::openmode opMode) {
    if (path.is_relative())
        path = projectPath / path;

    std::ofstream file(path, opMode);

    if (!file.is_open())
        return false;

    file << text;
    file.close();
    
    return true;
}

bool ResourceManager::WriteTextToFile(fs::path path, const std::wstring_view& text, std::ios::openmode opMode)
{
    if (path.is_relative())
        path = projectPath / path;

    std::wofstream file(path, opMode);

    if (!file.is_open())
        return false;

    file << text;
    file.close();

    return true;
}

std::string ResourceManager::ReadTextFromFile(fs::path path) {
    if (path.is_relative())
        path = projectPath / path;

    std::ifstream file(path);

    if (!file.is_open())
        return "";

    std::string allText = std::string(
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    );

    file.close();

    return allText;
}


fs::directory_iterator ResourceManager::DirectoryIterator(const fs::path& path) {
    return fs::directory_iterator(path);
}

fs::recursive_directory_iterator ResourceManager::DirectoryRecursiveIterator(const fs::path& path) {
    return fs::recursive_directory_iterator(path);
}

void ResourceManager::SetProjectPath(const fs::path& path)
{
    projectPath = path;
    if (directoryWatcher != nullptr) {
        directoryWatcher.reset();
    }
    directoryWatcher = std::make_shared<DirectoryWatcher>(path, Callback);
}


void ResourceManager::Callback(DirectoryWatcher::FileEventType action, const std::vector<std::filesystem::path>& name)
{
    switch (action)
    {
    case DirectoryWatcher::FILE_ADDED:
        Logger::LogInfoF("File added: {}", name[0].string());
        break;
    case DirectoryWatcher::FILE_REMOVED:
        Logger::LogInfoF("File removed: {}", name[0].string());
        break;
    case DirectoryWatcher::FILE_MODIFIED:
        Logger::LogInfoF("File modified: {}", name[0].string());
        break;
    case DirectoryWatcher::FILE_RENAMED:
        Logger::LogInfoF("File renamed from: {}", name[0].string());
        Logger::LogInfoF("File renamed to: {}", name[1].string());
        break;
    default:
        Logger::LogInfoF("File action: {}", (int)action);
        break;
    }
}