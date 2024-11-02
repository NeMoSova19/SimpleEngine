#include <Engine/FileManager/ResourceManager.hpp>
#include <Engine/Resources/TextResource.hpp>
#include <fstream>
void TextResource::Load(const std::filesystem::path& path) {
    data = ResourceManager::ReadTextFromFile(path);
}

void TextResource::Save(const std::filesystem::path& path) {
    ResourceManager::WriteTextToFile(path, data);
}

void TextResource::Release() {
    data.clear();
}


//std::shared_ptr<Resource> TextResource::Clone() const {
//    auto clone = std::make_shared<TextResource>(*this);
//    return clone;
//}

void JsonResource::Load(const std::filesystem::path& path) {
    std::string fileContent = ResourceManager::ReadTextFromFile(path);
    data = nlohmann::json::parse(fileContent);
}

void JsonResource::Save(const std::filesystem::path& path) {
    std::string fileContent = data.dump(4);  
    ResourceManager::WriteTextToFile(path, fileContent);
}

void JsonResource::Release() {
    data.clear();
}

void YamlResource::Load(const std::filesystem::path& path) {
    std::ifstream ifs("test.yaml");
    data = fkyaml::node::deserialize(ifs);
}

void YamlResource::Save(const std::filesystem::path& path) {
    std::string fileContent = fkyaml::node::serialize(data);
    ResourceManager::WriteTextToFile(path, fileContent);
}

void YamlResource::Release() {
    data = fkyaml::node();  
}

void IniResource::Load(const std::filesystem::path& path) {
    data = ini::open(path);
}

void IniResource::Save(const std::filesystem::path& path) {
    data.write(path);
}

void IniResource::Release() {
    data.clear(); 
}