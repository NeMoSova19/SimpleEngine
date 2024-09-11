#pragma once
#include <unordered_map>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Shader.hpp>
#include <SFML/Graphics/Font.hpp>

class ResourceManager {
public:
	static sf::Texture& GetTexture(std::string const& path) {
		if (Textures.contains(path)) {
			return *Textures[path];
		}
		Textures[path] = new sf::Texture;
		Textures[path]->loadFromFile(path);
		return *Textures[path];
	}

	static sf::Font& GetFont(std::string const& path) {
		if (Fonts.contains(path)) {
			return *Fonts[path];
		}
		Fonts[path] = new sf::Font;
		Fonts[path]->loadFromFile(path);
		return *Fonts[path];
	}

	static sf::Shader& GetShader(std::string const& name, std::string const& vertex, std::string const& frag) {
		if (Shaders.contains(name)) {
			return *Shaders[name];
		}
		Shaders[name] = new sf::Shader;
		Shaders[name]->loadFromFile(vertex, frag);
		return *Shaders[name];
	}
	static sf::Shader& GetShader(std::string const& name) {
		if (Shaders.contains(name)) {
			return *Shaders[name];
		}
		throw(std::exception("error"));
	}

private:
	static inline std::unordered_map<std::string, sf::Texture*> Textures;
	static inline std::unordered_map<std::string, sf::Shader*> Shaders;
	static inline std::unordered_map<std::string, sf::Font*> Fonts;
};