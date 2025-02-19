#include <Engine/FileManager/ResourceManager.hpp>
#include <Engine/FileManager/DirectoryWatcher.hpp>
#include <Windows.h>
#include <iostream>
#include <fstream>
#include <filesystem>

DirectoryWatcher::DirectoryWatcher(const std::filesystem::path& rootPath, Callback callback)
    : rootPath_(rootPath), callback_(callback)
{
    watcherFuture_ = std::async(std::launch::async, &DirectoryWatcher::watchDirectory, this);
}

DirectoryWatcher::~DirectoryWatcher() {
    stopWatching_ = true;

    std::filesystem::path tempFilePath = rootPath_ / "temp_file_for_termination.txt";
    std::ofstream tempFile(tempFilePath);
    tempFile.close();
    std::filesystem::remove(tempFilePath);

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
            TRUE,
            FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE,
            &bytesReturned,
            nullptr,
            nullptr))
        {
            if (stopWatching_) break;
            handleDirectoryChanges(buffer);
        }
    }

    CloseHandle(directoryHandle);
}

void DirectoryWatcher::handleDirectoryChanges(char* buffer) {
    if (stopWatching_) return;
    FILE_NOTIFY_INFORMATION* fni = reinterpret_cast<FILE_NOTIFY_INFORMATION*>(buffer);
    std::vector<std::filesystem::path> paths;
    DWORD action = fni->Action;

    do {
        std::wstring fileName(fni->FileName, fni->FileNameLength / sizeof(wchar_t));
        paths.emplace_back(fileName);

        if (fni->NextEntryOffset == 0) break;
        fni = reinterpret_cast<FILE_NOTIFY_INFORMATION*>(reinterpret_cast<BYTE*>(fni) + fni->NextEntryOffset);

    } while (true);

    callback_((FileEventType)action, paths);
}