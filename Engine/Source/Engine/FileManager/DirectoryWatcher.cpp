#include <Engine/FileManager/DirectoryWatcher.hpp>
#include <Windows.h>
#include <iostream>

DirectoryWatcher::DirectoryWatcher(const std::filesystem::path& rootPath, Callback callback)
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
    std::vector<std::filesystem::path> paths;
    DWORD action = fni->Action;

    do {
        paths.push_back(fni->FileName);

        if (fni->NextEntryOffset == 0) break;
        fni = reinterpret_cast<FILE_NOTIFY_INFORMATION*>(reinterpret_cast<BYTE*>(fni) + fni->NextEntryOffset);

    } while (true);

    callback_((FileEventType)action, paths);
}