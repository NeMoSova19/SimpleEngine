#pragma once
#include <Engine/FileManager/ResourceManager.hpp>
#include <Engine/System/Component.hpp>
#include <filesystem>
#include <set>

namespace fs = std::filesystem;


// Компаратор для сортировки
struct FileManagerComparator {
    bool operator()(const fs::directory_entry& lhs, const fs::directory_entry& rhs) const {
        // Сначала сортируем файлы (false < true для is_directory)
        if (lhs.is_directory() != rhs.is_directory()) {
            return lhs.is_directory(); // файлы < папки
        }
        // Затем сортируем по имени
        return lhs.path().filename().string() < rhs.path().filename().string();
    }
};


struct FileManagerGUI : public virtual GraphicComponent {

    fs::path current_path;
    fs::path copy_file;
    std::string selected_file;
    std::string rename_file;
    std::set<fs::directory_entry, FileManagerComparator> directory_entries;
    const float icon_width = 80.0f;
    const float icon_height = 25.0f;
    std::list<std::function<void(DirectoryWatcher::FileEventType, fs::path const&, fs::path const&)>>::iterator callback;

    void Awake() override;

    void Start() override;

	void OnGUI() override;

    void OnDestroy() override;

    void RefreshDirectory();

    EMPTYCLASSREGISTER(FileManagerGUI)
};