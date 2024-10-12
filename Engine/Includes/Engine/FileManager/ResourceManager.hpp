#pragma once
#include <Engine/FileManager/DirectoryWatcher.hpp>


namespace fs = std::filesystem;

class ResourceManager {
public:
    // Нужно организовать директорию, в которой будет создаваться файл по умолчанию
    // Директория по умолчанию - директория проекта
    
    // Если передался относительный путь, то соединять его с директорией по умолчанию
    // Иначе использовать полный путь

    // Создать файл
    static bool CreateFile(const fs::path& path);

    // Удалить файл
    static bool DeleteFile(const fs::path& path);

    // Скопировать файл
    static bool CopyFile(const fs::path& source, const fs::path& destination);

    // Переместить файл
    static bool MoveFile(const fs::path& source, const fs::path& destination);

    // Запись текста в файл
    static bool WriteTextToFile(const fs::path& path, const std::string_view& text);

    // Чтение текста из файла
    static std::string ReadTextFromFile(const fs::path& path);

    // Итерация по директории (обычная)
    static fs::directory_iterator DirectoryIterator(const fs::path& path);

    // Итерация по директории (рекурсивная)
    static fs::recursive_directory_iterator DirectoryRecursiveIterator(const fs::path& path);

    static inline fs::path projectPath;
    static inline std::shared_ptr<DirectoryWatcher> directoryWatcher{ nullptr };

    static void SetProjectPath(const fs::path& path);

    static void Callback(DirectoryWatcher::FileEventType, const std::vector<std::filesystem::path>&);
};










//#pragma once
//#include <unordered_map>
//#include <SFML/Graphics/Texture.hpp>
//#include <SFML/Graphics/Shader.hpp>
//#include <SFML/Graphics/Font.hpp>
//
//class ResourceManager {
//public:
//	static sf::Texture& GetTexture(std::string const& path) {
//		if (Textures.contains(path)) {
//			return *Textures[path];
//		}
//		Textures[path] = new sf::Texture;
//		Textures[path]->loadFromFile(path);
//		return *Textures[path];
//	}
//
//	static sf::Font& GetFont(std::string const& path) {
//		if (Fonts.contains(path)) {
//			return *Fonts[path];
//		}
//		Fonts[path] = new sf::Font;
//		Fonts[path]->loadFromFile(path);
//		return *Fonts[path];
//	}
//
//	static sf::Shader& GetShader(std::string const& name, std::string const& vertex, std::string const& frag) {
//		if (Shaders.contains(name)) {
//			return *Shaders[name];
//		}
//		Shaders[name] = new sf::Shader;
//		Shaders[name]->loadFromFile(vertex, frag);
//		return *Shaders[name];
//	}
//	static sf::Shader& GetShader(std::string const& name) {
//		if (Shaders.contains(name)) {
//			return *Shaders[name];
//		}
//		throw(std::exception("error"));
//	}
//
//private:
//	static inline std::unordered_map<std::string, sf::Texture*> Textures;
//	static inline std::unordered_map<std::string, sf::Shader*> Shaders;
//	static inline std::unordered_map<std::string, sf::Font*> Fonts;
//};