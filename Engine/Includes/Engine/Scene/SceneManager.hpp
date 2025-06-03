#pragma once
#include <Engine/Scene/Scene.hpp>
#include <Engine/Localization/Text.hpp>
#include <filesystem>
#include <unordered_map>
#include <memory>
#include <string>

struct ProjectData;

namespace fs = std::filesystem;

class SceneManager {
    friend Scene;
    friend ProjectData;

private:
    static inline std::list<std::shared_ptr<Scene>> scenes;
    static inline std::list<std::shared_ptr<Scene>> scenesOnDelete;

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
};