#pragma once
#include <Engine/Resources/Resource.hpp>
#include <SFML/Graphics.hpp>

class FontResource : public Resource {
public:
    sf::Font font;  // ״נטפע

    void Load(const std::filesystem::path& path) override;
    void Save(const std::filesystem::path& path) override;
    void Release() override;
};