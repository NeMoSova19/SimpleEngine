#pragma once
#include <SFML/Graphics/RenderTexture.hpp>
#include <SFML/System/Vector2.hpp>

namespace sf {

	struct Viewport : sf::RenderTexture {
		sf::Vector2f pos{ 0,0 };
	};

}
