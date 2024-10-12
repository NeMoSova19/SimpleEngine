#pragma once
#include <Engine/Resources/Resource.hpp>
#include <string>

// Текстовый ресурс (например, JSON)
class TextResource : public Resource {
public:
    std::string data;

    void Load(const std::filesystem::path& path) override;

    void Save(const std::filesystem::path& path) override;

    void Release() override;
    std::shared_ptr<Resource> Clone() const override;

};