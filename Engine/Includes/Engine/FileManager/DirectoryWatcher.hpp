#pragma once
#include <filesystem>
#include <functional>
#include <vector>
#include <future>

class DirectoryWatcher {
public:
    enum FileEventType {
        FILE_ADDED = 1,
        FILE_REMOVED,
        FILE_MODIFIED,
        FILE_RENAMED,
    };

    using Callback = std::function<void(FileEventType, const std::vector<std::filesystem::path>&)>;

    DirectoryWatcher(const std::filesystem::path& rootPath, Callback callback);
    ~DirectoryWatcher();

private:
    void watchDirectory();

    void handleDirectoryChanges(char* buffer);

    std::filesystem::path rootPath_;
    Callback callback_;
    bool stopWatching_{ false };
    std::future<void> watcherFuture_;
};
