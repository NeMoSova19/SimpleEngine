#include <Engine/FileManager/ResourceManager.hpp>
#include <Engine/Resources/TextResource.hpp>

void TextResource::Load(const std::filesystem::path& path) {
    data = ResourceManager::ReadTextFromFile(path);
}

void TextResource::Save(const std::filesystem::path& path) {
    ResourceManager::WriteTextToFile(path, data);
}

void TextResource::Release() {
    data.clear();
}

std::shared_ptr<Resource> TextResource::Clone() const {
    auto clone = std::make_shared<TextResource>(*this);
    return clone;
}