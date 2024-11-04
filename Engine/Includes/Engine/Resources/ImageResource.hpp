#pragma once
#include <Engine/Resources/Resource.hpp>
#include <SFML/Graphics.hpp>

class ImageResource : public Resource {
public:
    
    sf::Texture texture;  // Текстура для изображения

    bool Load(const std::filesystem::path& path) override;
    bool Save(const std::filesystem::path& path) override; 
    void Release() override;
};
