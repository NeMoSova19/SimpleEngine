#pragma once
#include <Engine/Resources/Resource.hpp>
#include <SFML/Graphics.hpp>

class ImageResource : public Resource {
public:
    
    sf::Texture texture;  // Текстура для изображения
    sf::Image image;

    void Load(const std::filesystem::path& path) override;
    void Save(const std::filesystem::path& path) override; 
    void Release() override;
};
