#pragma once
#include <Editor/Components/CommandHistory.hpp>
#include <Engine/Localization/Text.hpp>
#include <Engine/Scene/Scene.hpp>
#include <unordered_map>
#include <filesystem>
#include <memory>
#include <string>

struct ProjectData;

namespace fs = std::filesystem;

class ENGINE_API SceneManager {
    friend Scene;
    friend ProjectData;

private:
    static inline size_t savedStep{ 0 };
    static inline std::list<std::shared_ptr<Scene>> scenes;
    static inline std::list<std::shared_ptr<Scene>> scenesOnDelete;

    static void OnHistoryChanged();

public:
    static const std::list<std::shared_ptr<Scene>>& GetScenes();
    static std::shared_ptr<Scene> GetLastScene();

    static void Save();

    static void Reload();

    static void CreateNewScene(Text const& name = "NewScene", bool security = false);

    static void DeleteScene(Text const& name);

    static void DeleteAll();
  
    static void LoadScene(fs::path const& path);
    
    static void UnloadScene(fs::path const& path);

private:
    static inline struct _ {
        _() {
            CommandHistory::onHistoryChanged.Add(OnHistoryChanged);
        }
    } __init_class__;
};