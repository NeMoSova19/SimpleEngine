#include <filesystem>
#include <memory>
#include <unordered_map>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <Windows.h>
#include <Engine/System/FileManager.hpp>





DirectoryWatcher::DirectoryWatcher(const std::wstring& rootPath, Callback callback)
    : rootPath_(rootPath), callback_(callback)
{
    watcherFuture_ = std::async(std::launch::async, &DirectoryWatcher::watchDirectory, this);
}

DirectoryWatcher::~DirectoryWatcher() {
    stopWatching_ = true;
    if (watcherFuture_.valid()) {
        watcherFuture_.get();
    }
}

void DirectoryWatcher::watchDirectory() {
    HANDLE directoryHandle = CreateFileW(
        rootPath_.c_str(),
        FILE_LIST_DIRECTORY,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr,
        OPEN_EXISTING,
        FILE_FLAG_BACKUP_SEMANTICS,
        nullptr
    );

    if (directoryHandle == INVALID_HANDLE_VALUE) {
        std::cerr << "Failed to open directory handle." << std::endl;
        return;
    }

    char buffer[1024];
    DWORD bytesReturned;

    while (!stopWatching_) {
        if (ReadDirectoryChangesW(
            directoryHandle,
            buffer,
            sizeof(buffer),
            TRUE,  // Recursive monitoring of subdirectories
            FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE,
            &bytesReturned,
            nullptr,
            nullptr))
        {
            handleDirectoryChanges(buffer);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    CloseHandle(directoryHandle);
}

void DirectoryWatcher::handleDirectoryChanges(char* buffer) {
    FILE_NOTIFY_INFORMATION* fni = reinterpret_cast<FILE_NOTIFY_INFORMATION*>(buffer);
    std::vector<std::wstring> paths;
    DWORD action = fni->Action;

    do {
        paths.push_back(fni->FileName);

        if (fni->NextEntryOffset == 0) break;
        fni = reinterpret_cast<FILE_NOTIFY_INFORMATION*>(reinterpret_cast<BYTE*>(fni) + fni->NextEntryOffset);

    } while (true);

    callback_((FileEventType)action, paths);
}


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
    directoryWatcher = std::make_shared<DirectoryWatcher>(path,Callback);
}

void ResourceManager::Callback(DirectoryWatcher::FileEventType action, const std::vector<std::wstring>& name)
{
    switch (action)
    {
    case DirectoryWatcher::FILE_ADDED:
        std::cout << "File added: " << Wstring2String(name[0]) << std::endl;
        break;
    case DirectoryWatcher::FILE_REMOVED:
        std::cout << "File removed: " << Wstring2String(name[0]) << std::endl;
        break;
    case DirectoryWatcher::FILE_MODIFIED:
        std::cout << "File modified: " << Wstring2String(name[0]) << std::endl;
        break;
    case DirectoryWatcher::FILE_RENAMED:
        std::cout << "File renamed from: " << Wstring2String(name[0]) << std::endl;
        std::cout << "File renamed to: " << Wstring2String(name[1]) << std::endl;
        break;
    default:
        std::cout << "Unknown action: " << action << std::endl;
        break;
    }
}



void TextResource::Load(const fs::path& path) {
    data = ResourceManager::ReadTextFromFile(path);
}

void TextResource::Save(const fs::path& path) {
    ResourceManager::WriteTextToFile(path,data);
}

void TextResource::Release() {
    data.clear();
}

std::shared_ptr<Resource> TextResource::Clone() const {
    auto clone = std::make_shared<TextResource>(*this);
    return clone;
}

   

//int main() {
//
//    ResourceManager::SetProjectPath(LR"(external\local-path)");
//    std::cout << "Press Enter to stop watching...\n";
//    std::cin.get();
//
//    return 0;
//}