#pragma once
#include <Engine/Resources/Resource.hpp>
#include <SFML/Graphics.hpp>

class FontResource : public Resource {
public:
    sf::Font font;  // ״נטפע

    bool Load(const std::filesystem::path& path) override;
    bool Save(const std::filesystem::path& path) override;
    void Release() override;
};