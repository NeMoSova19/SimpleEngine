#include <Engine/FileManager/ResourceManager.hpp>
#include <fstream>
#include <iostream>

bool ResourceManager::CreateFile(const fs::path& path) {
    if (path.has_parent_path() and fs::exists(path.parent_path())) {
        fs::create_directories(path.parent_path());
    }
    std::ofstream file(path);
    return file.is_open();
}

bool ResourceManager::DeleteFile(const fs::path& path) {
    return fs::remove(path);
}

bool ResourceManager::CopyFile(const fs::path& source, const fs::path& destination) {
    if (fs::exists(source)) {
        if (destination.has_parent_path() and fs::exists(destination.parent_path())) {
            fs::create_directories(destination.parent_path());
        }
        fs::copy_file(source, destination, fs::copy_options::overwrite_existing);
        return true;
    }
    return false;
}


bool ResourceManager::MoveFile(const fs::path& source, const fs::path& destination) {
    if (fs::exists(source)) {
        if (destination.has_parent_path() and fs::exists(destination.parent_path())) {
            fs::create_directories(destination.parent_path());
        }
        fs::rename(source, destination);
        return true;
    }
    return false;
}

bool ResourceManager::WriteTextToFile(const fs::path& path, const std::string_view& text) {
    std::ofstream file(path);
    if (file.is_open()) {
        file << text;
        file.close();
        return true;
    }
    return false;
}

std::string ResourceManager::ReadTextFromFile(const fs::path& path) {
    std::ifstream file(path);
    if (file.is_open()) {
        return std::string((std::istreambuf_iterator<char>(file)),
            std::istreambuf_iterator<char>());
    }
    return "";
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
        std::cout << "File added: " << name[0] << std::endl;
        break;
    case DirectoryWatcher::FILE_REMOVED:
        std::cout << "File removed: " << name[0] << std::endl;
        break;
    case DirectoryWatcher::FILE_MODIFIED:
        std::cout << "File modified: " << name[0] << std::endl;
        break;
    case DirectoryWatcher::FILE_RENAMED:
        std::cout << "File renamed from: " << name[0] << std::endl;
        std::cout << "File renamed to: " << name[1] << std::endl;
        break;
    default:
        std::cout << "Unknown action: " << action << std::endl;
        break;
    }
}