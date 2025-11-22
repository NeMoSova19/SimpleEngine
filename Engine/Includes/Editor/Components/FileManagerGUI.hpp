#pragma once
#include <Engine/FileManager/FileManager.hpp>
#include <Engine/Events/Subscribe.hpp>
#include <Engine/Core/Component.hpp>
#include <mutex>
#include <filesystem>
#include <set>
#include <Editor/Settings.hpp>

namespace fs = std::filesystem;


// Компаратор для сортировки
struct EDITOR_API FileManagerComparator {
    bool operator()(const fs::directory_entry& lhs, const fs::directory_entry& rhs) const {
        // Сначала сортируем файлы (false < true для is_directory)
        if (lhs.is_directory() != rhs.is_directory()) {
            return lhs.is_directory(); // файлы < папки
        }
        // Затем сортируем по имени
        return lhs.path().filename().string() < rhs.path().filename().string();
    }
};


struct EDITOR_API FileManagerGUI : public virtual GraphicComponent {

    fs::path current_path;
    fs::path copy_file;
    std::string selected_file;
    std::string rename_file;
    std::set<fs::directory_entry, FileManagerComparator> directory_entries;
    const float icon_width = 50.0f;
    const float icon_height = 50.0f;
    Subscribe fileManager_sub;
    std::mutex mutex;

    void Awake() override;

    void Start() override;

	void OnGUI() override;

    void OnDestroy() override;

    void RefreshDirectory();

    void OnRefreshDirectory(FileSystemEventType, fs::path);

    EMPTYCLASSREGISTER(FileManagerGUI)
};