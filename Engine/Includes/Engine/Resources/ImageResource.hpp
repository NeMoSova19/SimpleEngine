#pragma once
#include <Engine/Resources/Resource.hpp>
#include <SFML/Graphics.hpp>

class ImageResource : public Resource {
public:
    sf::Texture texture;  // Текстура для изображения

    void Load(const std::filesystem::path& path) override;
    void Save(const std::filesystem::path& path) override; // Обычно текстуры не сохраняются
    void Release() override;
};
