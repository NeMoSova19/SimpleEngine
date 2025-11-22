#pragma once
#include <Engine/Localization/Text.hpp>
#include <nlohmann/json.hpp>
#include <filesystem>
#include <string>
#include <memory>
//#include <Engine/Core/Delegate.hpp>

struct GameObject;
class SceneManager;

using Json = nlohmann::json;
namespace fs = std::filesystem;

class ENGINE_API Scene {
    friend SceneManager;

private:
    Text name;     // имя сцены
    fs::path filePath{};          // Путь к файлу сцены
    std::shared_ptr<GameObject> root{ nullptr }; // Корневой объект сцены (уникальный владелец)
    bool isLoaded{ false };       // Флаг загруженности
    bool isActive{ false };       // Флаг активности
    bool isDeleted{ false };
    
    bool isSecure{ false };

    explicit Scene(Text name);            // Создание нового
    explicit Scene(const fs::path& path); // Из файла

    Scene(Scene const&) = delete;

public:
    static inline std::unordered_map<std::string, std::function<void(Json)>> onLoadAditions;
    static inline std::unordered_map<std::string, std::function<Json()>> onSaveAditions;

    Text GetName() const;
    void SetName(Text name);

    bool Delete();
    bool Reload();
    bool Save();

    std::shared_ptr<GameObject> GetRoot() const;

    bool IsLoaded() const;
    bool IsActive() const;
    bool IsSecure() const;

    void SetActive(bool active);

private:
    static bool FindInScenes(std::string const& fileName);

    static std::string FixFileName(std::string const& fileName);

    void LoadFromFile();

    void SaveToFile();

    void DeleteFile();

    void RecursiveLoadGO(Json& data, std::shared_ptr<GameObject> root);
};