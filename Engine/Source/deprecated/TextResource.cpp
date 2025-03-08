#include <Engine/FileManager/ResourceManager.hpp>
#include <Engine/Resources/TextResource.hpp>
#include <fstream>
bool TextResource::Load(const std::filesystem::path& path) {
    data = ResourceManager::ReadTextFromFile(path);
    if (data.empty()) {
        return false;
    }
    return true;
}

bool TextResource::Save(const std::filesystem::path& path) {
    return ResourceManager::WriteTextToFile(path, data);
}

void TextResource::Release() {
    data.clear();
}


//std::shared_ptr<Resource> TextResource::Clone() const {
//    auto clone = std::make_shared<TextResource>(*this);
//    return clone;
//}

bool JsonResource::Load(const std::filesystem::path& path) {
    std::string fileContent = ResourceManager::ReadTextFromFile(path);
    data = nlohmann::json::parse(fileContent);
    if (data.empty()) {
        return false;
    }
    return true;
}

bool JsonResource::Save(const std::filesystem::path& path) {
    std::string fileContent = data.dump(4);  
    return ResourceManager::WriteTextToFile(path, fileContent);
}

void JsonResource::Release() {
    data.clear();
}

bool YamlResource::Load(const std::filesystem::path& path) {
    std::ifstream ifs("test.yaml");
    data = fkyaml::node::deserialize(ifs);
    if (data.empty()) {
        return false;
    }
    return true;
}

bool YamlResource::Save(const std::filesystem::path& path) {
    std::string fileContent = fkyaml::node::serialize(data);
    return ResourceManager::WriteTextToFile(path, fileContent);
}

void YamlResource::Release() {
    data = fkyaml::node();  
}

bool IniResource::Load(const std::filesystem::path& path) {
    data = ini::open(path);
    if (data.empty()) {
        return false;
    }
    return true;
}

bool IniResource::Save(const std::filesystem::path& path) {
    data.write(path); // Исправить внутреннюю функцию
    return true;

}

void IniResource::Release() {
    data.clear(); 
}