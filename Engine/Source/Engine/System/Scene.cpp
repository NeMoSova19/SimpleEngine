#include <Engine/FileManager/ResourceManager.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/SceneManager.hpp>
#include <Engine/System/GameObject.hpp>
#include <Engine/System/Scene.hpp>
#include <nlohmann/json.hpp>
#include <unordered_set>
#include <fstream>
#include <regex>

using Json = nlohmann::json;

Scene::Scene(Text _name) : isLoaded(true), isActive(true)
{
    name = FixFileName(_name);
	filePath = "Scenes\\" + name.string() + ".scene";
    root = GameObject::CreateRoot(name); // std::make_shared<GameObject>(true, name);// (new GameObject(true, name))->GetMySharedPtr<GameObject>();
	//SaveToFile();
}

Scene::Scene(const fs::path& path)
{
	filePath = path;
    root = GameObject::CreateRoot(name); //std::make_shared<GameObject>(true, name);// (new GameObject(true, name))->GetMySharedPtr<GameObject>();
	LoadFromFile();
}

Text Scene::GetName() const
{
	return name;
}

void Scene::SetName(Text name)
{
    std::string newName = FixFileName(name);
    fs::path newPath = "Scenes\\" + newName + ".scene";
    if (ResourceManager::RenameFile(filePath, newPath)) {
        name = newName;
        filePath = newPath;
    }
}

bool Scene::Delete()
{
    root.reset();
    isDeleted = true;
    
    std::list<std::shared_ptr<Scene>>::iterator u;
    for (u = SceneManager::scenes.begin(); u != SceneManager::scenes.end(); u++) {
        if (u->get() == this) {
            SceneManager::scenesOnDelete.emplace_back(*u);
            SceneManager::scenes.erase(u);
            return true;
        }
    }

    return true;
}

bool Scene::Reload()
{
    root = GameObject::CreateRoot(name);
    LoadFromFile();
    return true;
}

bool Scene::Save()
{
    if (isDeleted) {
        DeleteFile();
        return true;
    }
    SaveToFile();
	return true;
}

std::shared_ptr<GameObject> Scene::GetRoot() const
{
	return root;
}

bool Scene::IsLoaded() const
{
	return isLoaded;
}

bool Scene::IsActive() const
{
	return isActive;
}

bool Scene::IsSecure() const
{
    return isSecure;
}

void Scene::SetActive(bool active)
{
    isActive = active;
}

bool Scene::FindInScenes(std::string const& fileName) {
    for (auto& u : SceneManager::scenes) {
        if (u->name.string() == fileName) return true;
    }
    return false;
}

std::string Scene::FixFileName(std::string const& fileName)
{
    if (!FindInScenes(fileName)) return fileName;

    // Регулярное выражение для поиска имен вида "базовое_имя(число)"
    std::string baseName = fileName;
    std::regex pattern(baseName + R"(\((\d+)\))"); // Шаблон: базовое_имя(число)
    std::unordered_set<int> usedIndices;

    for (const auto& scene : SceneManager::scenes) {
        std::smatch match;
        if (std::regex_match(scene->name.string(), match, pattern)) {
            // Извлекаем число из скобок
            int index = std::stoi(match[1].str());
            usedIndices.insert(index);
        }
    }

    // Находим минимальный доступный индекс
    int newIndex = 1;
    while (usedIndices.find(newIndex) != usedIndices.end()) {
        ++newIndex;
    }

    // Формируем новое имя с индексом
    return baseName + "(" + std::to_string(newIndex) + ")";
}

void Scene::RecursiveLoadGO(Json& data, std::shared_ptr<GameObject> root) {
    for (auto& obj_data : data) {
        Text name;
        std::string uuid; Type uuidT = Type::GetType(uuid);
        bool isActive; Type isActiveT = Type::GetType(isActive);
        Type::GetType(name).FromJson(obj_data["name"]);
        uuidT.FromJson(obj_data["uuid"]);
        isActiveT.FromJson(obj_data["isActive"]);
        auto obj = GameObject::CreateOnParent(name, root);
        obj->SetUUID(uuid);
        obj->SetActive(isActive);
        for (auto& comp_data : obj_data["components"]) {
            size_t hash; Type::GetType(hash).FromJson(comp_data["hash"]);
            uuidT.FromJson(comp_data["uuid"]);
            auto comp = obj->AddComponent(hash);
            Type::GetType(*comp).FromJson(comp_data["data"]);
            comp->SetUUID(uuid);
        }
        RecursiveLoadGO(obj_data["children"], obj);

    }
}

void Scene::LoadFromFile()
{
    ResourceManager::AtomicFileReadEx(filePath, [&](std::ifstream& f) 
        {
            Json data = Json::parse(f);
            try {
                Type::GetType(name).FromJson(data["name"]);
                Type::GetType(filePath).FromJson(data["filePath"]);
                RecursiveLoadGO(data["objects"], root);
            }
            catch (...) {}
        }
    );
}

void RecursiveSaveGO(Json &data, std::shared_ptr<GameObject> go) {
    for (auto& u : go->GetChildren()) {
        Json obj_data;
        obj_data["name"] = Type::GetTypeTemp(u->GetName()).ToJson();
        obj_data["uuid"] = Type::GetTypeTemp(u->GetUUID()).ToJson();
        obj_data["isActive"] = Type::GetTypeTemp(u->GetActive()).ToJson();
        //obj_data["childrenCount"] = Type::GetTypeTemp(u->GetChildrenCount()).ToJson();
        for (auto& pair : u->GetComponentsRef()) {
            Json comp_data;
            comp_data["hash"] = Type::GetType(pair.first).ToJson();
            comp_data["uuid"] = Type::GetTypeTemp(pair.second->GetUUID()).ToJson();
            comp_data["data"] = Type::GetType(*pair.second.get()).ToJson();

            obj_data["components"].push_back(comp_data);
        }
        RecursiveSaveGO(obj_data["children"], u);
        data.push_back(obj_data);
    }
}

std::string GetTimeForSave() {
    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);

    std::ostringstream wss;
    wss << std::put_time(now, "%d.%m.%Y %H:%M:%S");

    return wss.str();
}

void Scene::SaveToFile()
{
    Json data;

    data["time"] = Type::GetTypeTemp(GetTimeForSave()).ToJson();
    data["name"] = Type::GetType(name).ToJson();
    data["filePath"] = Type::GetType(filePath).ToJson();
    RecursiveSaveGO(data["objects"], root);

    ResourceManager::AtomicFileWrite(filePath, [&](std::ofstream& f) 
        {
            f << data;
        }
    );
}

void Scene::DeleteFile()
{
    ResourceManager::DeleteFile(filePath);
}
