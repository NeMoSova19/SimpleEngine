#pragma once
#include <filesystem>
#include <unordered_map>
#include <string>
#include <future>


namespace fs = std::filesystem;

class DirectoryWatcher {
public:
    enum FileEventType {
        FILE_ADDED = 1,
        FILE_REMOVED,
        FILE_MODIFIED,
        FILE_RENAMED,
    };

    using Callback = std::function<void(FileEventType, const std::vector<std::wstring>&)>;


    DirectoryWatcher(const std::wstring& rootPath, Callback callback);
    ~DirectoryWatcher();

private:
    void watchDirectory();

    void handleDirectoryChanges(char* buffer);

    std::wstring rootPath_;
    Callback callback_;
    bool stopWatching_{ false };
    std::future<void> watcherFuture_;
};

inline std::string Wstring2String(std::wstring const& str) {
    return std::string(str.begin(), str.end());
}






class Resource {
public:
    virtual ~Resource() = default;

    virtual void Load(const fs::path& path) = 0;
    virtual void Save(const fs::path& path) = 0;
    virtual void Release() = 0;
    virtual std::shared_ptr<Resource> Clone() const = 0; // Метод для копирования ресурса

    static inline std::unordered_map<fs::path, std::shared_ptr<Resource>> resourceStorage;


    template <class T>
    static std::shared_ptr<T> Create(const fs::path& path) {
        //fs::path hardLinkDir = R"(external\local-path)";
        //if (!fs::exists(hardLinkDir)) {
        //    fs::create_directories(hardLinkDir);
        //}

        //fs::create_hard_link(path, hardLink);


        //fs::path canonicalPath = fs::(hardLink);
        //std::cout << "Canonical path: " << canonicalPath << std::endl;

        std::shared_ptr<T> newResource = std::make_shared<T>();
        //resourceStorage[hardLink] = newResource;
        newResource->Load(path);
        return newResource;
    }
};



class ResourceManager {
public:
    // Нужно организовать директорию, в которой будет создаваться файл по умолчанию
    // Директория по умолчанию - директория проекта

    // Создать файл
    static bool CreateFile(const fs::path& path);

    // Удалить файл
    static bool DeleteFile(const fs::path& path);

    // Скопировать файл
    static bool CopyFile(const fs::path& source, const fs::path& destination);

    // Переместить файл
    static bool MoveFile(const fs::path& source, const fs::path& destination);

    // Запись текста в файл
    static bool WriteTextToFile(const fs::path& path, const std::string_view& text);

    // Чтение текста из файла
    static std::string ReadTextFromFile(const fs::path& path);

    // Итерация по директории (обычная)
    static fs::directory_iterator DirectoryIterator(const fs::path& path);

    // Итерация по директории (рекурсивная)
    static fs::recursive_directory_iterator DirectoryRecursiveIterator(const fs::path& path);

    static inline fs::path projectPath;
    static inline std::shared_ptr<DirectoryWatcher> directoryWatcher{ nullptr };

    static void SetProjectPath(const fs::path& path);

    static void Callback(DirectoryWatcher::FileEventType, const std::vector<std::wstring>&);
};

// Текстовый ресурс (например, JSON)
class TextResource : public Resource {
public:
    std::string data;

    void Load(const fs::path& path) override;

    void Save(const fs::path& path) override;

    void Release() override;
    std::shared_ptr<Resource> Clone() const override;

};

