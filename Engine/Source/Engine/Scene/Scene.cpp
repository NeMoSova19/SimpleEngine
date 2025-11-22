#include <Engine/FileManager/FileManager.hpp>
#include <Engine/Core/ITransform.hpp>
#include <Engine/Scene/SceneManager.hpp>
#include <Engine/Core/Transform2D.hpp>
#include <Engine/Core/Transform3D.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Scene/Scene.hpp>
#include <nlohmann/json.hpp>
#include <unordered_set>
#include <fstream>
#include <regex>
#include <Engine/Debug/Logger.hpp>
#include <Engine/Debug/PerformanceProfiler.hpp>

using Json = nlohmann::json;

Scene::Scene(Text _name) : isLoaded(true), isActive(true)
{
    name = FixFileName(_name);
	filePath = "Scenes\\" + name.string() + ".scene";
    root = GameObject::CreateRoot(name);
    root->transform->SetSize3D(0);
	//SaveToFile();
}

Scene::Scene(const fs::path& path)
{
	filePath = path;
    root = GameObject::CreateRoot(path.filename().replace_extension().string());
    root->transform->SetSize3D(0);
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
    root->transform->SetSize3D(0);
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
        GameObject::LoadFromJson(obj_data, root);
        //Text name;
        //std::string uuid;
        //bool isActive;
        //size_t hash;
        //Typer::Get<Text>()._from_json(&name, obj_data["name"], 0);
        //Typer::Get<std::string>()._from_json(&uuid, obj_data["uuid"], 0);
        //Typer::Get<bool>()._from_json(&isActive, obj_data["isActive"], 0);
        //
        //auto& transform = obj_data["transform"];
        //std::string transform_uuid;
        //size_t transform_hash;
        //
        //Typer::Get<std::string>()._from_json(&transform_uuid, transform["uuid"], 0);
        //Typer::Get<size_t>()._from_json(&transform_hash, transform["hash"], 0);
        //
        //
        //std::shared_ptr<GameObject> obj;
        //void* transform_ptr{ nullptr };
        //
        //if (transform_hash == typeid(Transform2D).hash_code()) {
        //    obj = GameObject::CreateOnParent(name, root);
        //    transform_ptr = dynamic_cast<Transform2D*>(obj->transform.get());
        //}
        //else {
        //    obj = GameObject::CreateOnParent3D(name, root);
        //    transform_ptr = dynamic_cast<Transform3D*>(obj->transform.get());
        //}
        //obj->transform->SetUUID(transform_uuid);
        //Typer::Get(transform_hash)._from_json(transform_ptr, transform["data"], 0);
        //
        //obj->SetUUID(uuid);
        //obj->SetActive(isActive);
        //
        //for (auto& comp_data : obj_data["components"]) {
        //    Typer::Get<std::string>()._from_json(&uuid, comp_data["uuid"], 0);
        //    Typer::Get<size_t>()._from_json(&hash, comp_data["hash"], 0);
        //
        //    if (!StaticClassInfo::HasType(hash)) {
        //        Logger::LogErrLST("Not found Component with hash {} for {} GameObject", hash, name.string());
        //        continue;
        //    }
        //
        //    auto sci = StaticClassInfo::GetInfo(hash);
        //    auto comp = obj->AddComponent(hash);
        //
        //    auto ptr = sci->cast_to_derived_from_component(comp);
        //    Typer::Get(hash)._from_json(ptr.get(), comp_data["data"], 0);
        //    comp->SetUUID(uuid);
        //}
        //RecursiveLoadGO(obj_data["children"], obj);
        //
    }
}

void Scene::LoadFromFile()
{
    PerformanceProfiler pp("Scene::LoadFromFile");
    ResourceManager::AtomicFileReadEx(filePath, [&](std::ifstream& f) 
        {
            Json data = Json::parse(f);
            try {
                Type::GetType(name).FromJson(data["name"]);
                Type::GetType(filePath).FromJson(data["filePath"]);
                RecursiveLoadGO(data["objects"], root);
                if (data.contains("additions")) {
                    for (auto& [key, value] : data.items()) {
                        if (onLoadAditions.contains(key)) onLoadAditions[key](value);
                    }
                }
                Type::UpdateJsonPtrs();
            }
            catch (...) {
                std::cout << "Error in Scene::LoadFromFile 160\n";
            }
        }
    );
}

void RecursiveSaveGO(Json &data, std::shared_ptr<GameObject> go) {
    for (auto& u : go->GetChildren()) {
        //Json obj_data;
        //obj_data["name"] = Type::GetTypeTemp(u->GetName()).ToJson();
        //obj_data["uuid"] = Type::GetTypeTemp(u->GetUUID()).ToJson();
        //obj_data["isActive"] = Type::GetTypeTemp(u->GetActive()).ToJson();
        //
        //auto& transform = obj_data["transform"];
        //transform["uuid"] = Type::GetTypeTemp(u->transform->GetUUID()).ToJson();
        //
        //if (Transform2D* ptr2d = dynamic_cast<Transform2D*>(u->transform.get())) {
        //    transform["data"] = Typer::Get(typeid(Transform2D).hash_code())._to_json(ptr2d, 0);
        //    transform["hash"] = typeid(Transform2D).hash_code();
        //}
        //
        //else if (Transform3D* ptr3d = dynamic_cast<Transform3D*>(u->transform.get())) {
        //    transform["data"] = Typer::Get(typeid(Transform3D).hash_code())._to_json(ptr3d, 0);
        //    transform["hash"] = typeid(Transform3D).hash_code();
        //}
        //
        //for (auto& pair : u->GetComponentsRef()) {
        //    Json comp_data;
        //    comp_data["hash"] = Type::GetType(pair.first).ToJson();
        //    comp_data["uuid"] = Type::GetTypeTemp(pair.second->GetUUID()).ToJson();
        //    
        //    auto sci = StaticClassInfo::GetInfo(pair.first);
        //    auto ptr = sci->cast_to_derived_from_component(pair.second);
        //    comp_data["data"] = Typer::Get(pair.first)._to_json(ptr.get(), 0);
        //
        //    obj_data["components"].push_back(comp_data);
        //}
        //RecursiveSaveGO(obj_data["children"], u);
        data.push_back(u->SaveToJson());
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
    PerformanceProfiler pp("Scene::SaveToFile");
    Json data;

    data["time"] = Type::GetTypeTemp(GetTimeForSave()).ToJson();
    data["name"] = Type::GetType(name).ToJson();
    data["filePath"] = Type::GetType(filePath).ToJson();
    //RecursiveSaveGO(data["objects"], root);

    for (auto& u : root->GetChildren()) {
        data["objects"].push_back(u->SaveToJson());
    }

    for (auto& [key, value] : onSaveAditions) {
        data["additions"][key] = value();
    }
    if (data.contains("additions")) {
        for (auto& [key, value] : data.items()) {
            if (onLoadAditions.contains(key)) onLoadAditions[key](value);
        }
    }

    ResourceManager::AtomicFileWrite(filePath, [&](std::ofstream& f) 
        {
            f << data;
        }
    );
}

void Scene::DeleteFile()
{
    ResourceManager::DeleteFileM(filePath);
}
