#pragma once
#include <Engine/Events/Delegate.hpp>
#include <filesystem>
#include <functional>
#include <vector>
#include <future>

class ENGINE_API DirectoryWatcher {
public:
    enum FileEventType {
        FILE_ADDED = 1,
        FILE_REMOVED,
        FILE_MODIFIED,
        FILE_RENAMED,
    };

    //using Callback = std::function<void(FileEventType, const std::vector<std::filesystem::path>&)>;

    DirectoryWatcher(const std::filesystem::path& rootPath, Delegate<void(FileEventType, std::filesystem::path, std::filesystem::path)>& callback);
    ~DirectoryWatcher();

private:
    void watchDirectory();

    void handleDirectoryChanges(char* buffer);

    //Callback callback_;

    std::filesystem::path rootPath_;
    bool stopWatching_{ false };
    std::future<void> watcherFuture_;
    Delegate<void(FileEventType, std::filesystem::path, std::filesystem::path)>* onFileSystemEdit;
};
