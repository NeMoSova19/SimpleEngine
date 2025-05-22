#pragma once
#include <Engine/FileManager/DirectoryWatcher.hpp>
#include <Engine/Events/Delegate.hpp>
#include <set>


#ifdef CopyFile
#undef CopyFile
#endif

#ifdef MoveFile
#undef MoveFile
#endif

namespace fs = std::filesystem;

class ResourceManager {
public:

    static inline fs::path FullPath(fs::path path);

    // переписать
    // Создаёт файл 
    // При относительном пути создаст файл относительно директории проекта
    // Возвращает полный путь до созданного файла
    // В случае невозможности создания файла вернет пустую строку
    // Если файл существует то вернет полный путь до него
    static fs::path CreateFileM(fs::path path);

    static fs::path CreateFolder(fs::path path);

    // Удалить файл
    static bool DeleteFileM(fs::path path);

    static bool Exists(fs::path path);

    // Скопировать файл
    static bool CopyFile(fs::path source, fs::path destination);

    // Скопировать директорию
    static bool CopyDirectory(fs::path source, fs::path destination);

    // Скопировать директории рекурсивно
    static bool CopyDirectoryRecursive(fs::path source, fs::path destination);

    // Переместить файл
    static bool MoveFile(fs::path source, fs::path destination);

    // Переименовать файл
    static bool RenameFile(fs::path const& oldName, fs::path const& newName);

    // Запись текста в файл
    //static bool WriteTextToFile(fs::path path, const std::string_view& text, std::ios::openmode opMode = std::ios::trunc);
    //static bool WriteTextToFile(fs::path path, const std::wstring_view& text, std::ios::openmode opMode = std::ios::trunc);

    // Чтение текста из файла
    //static std::string ReadTextFromFile(fs::path path);

    static void IterateOverAllProjectFiles(fs::path extension, std::function<void(fs::path)> f);
    static void IterateOverAllProjectFiles(std::set<fs::path> extension, std::function<void(fs::path)> f);

    // Итерация по директории (обычная)
    static fs::directory_iterator DirectoryIterator(const fs::path& path);

    // Итерация по директории (рекурсивная)
    static fs::recursive_directory_iterator DirectoryRecursiveIterator(const fs::path& path);

    static void AtomicFileWrite(const fs::path& fileName, std::function<void(std::ofstream&)> func);

    static void AtomicFileReadEx(const fs::path& fileName, std::function<void(std::ifstream&)> func);

    static std::string AtomicFileRead(const fs::path& fileName);

    static void SetProjectPath(const fs::path& path);

    static void DirectoryWatcherInit();

    static void Callback(DirectoryWatcher::FileEventType, const std::vector<std::filesystem::path>&);

    //static std::list<std::function<void(DirectoryWatcher::FileEventType, fs::path const&, fs::path const&)>>::iterator AddCallbackOnFileSystemEdit(std::function<void(DirectoryWatcher::FileEventType, fs::path const&, fs::path const&)> f);
    //static void EraseCallbackOnFileSystemEdit(std::list<std::function<void(DirectoryWatcher::FileEventType, fs::path const&, fs::path const&)>>::iterator it);
    
    static inline std::shared_ptr<DirectoryWatcher> directoryWatcher{ nullptr };

    //static inline std::list<std::function<void(DirectoryWatcher::FileEventType, fs::path const&, fs::path const&)>> onFileSystemEdit;
    static inline Delegate<void(DirectoryWatcher::FileEventType, fs::path, fs::path)> onFileSystemEdit;

    static inline fs::path EnginePath;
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