#include <Engine/FileManager/FileManager.hpp>
#include <Engine/Debug/Logger.hpp>
#include <fstream>
#include <iostream>

fs::path ResourceManager::FullPath(fs::path path)
{
    return path.is_relative() ? (fs::current_path() / path) : path;
}

fs::path ResourceManager::CreateFileM(fs::path path) {
    if (path.has_parent_path() && !fs::exists(path.parent_path()))
        fs::create_directories(path.parent_path());

    if (fs::exists(path))
        return path;

    std::ofstream file(path);

    if (!file.is_open())
        return path;

    file.close();

    return path;
}

fs::path ResourceManager::CreateFolder(fs::path path)
{
    fs::create_directories(path);
    return path;
}

bool ResourceManager::DeleteFileM(fs::path path) {
    return fs::remove_all(path);
}

bool ResourceManager::Exists(fs::path path)
{
    return fs::exists(path);
}

bool ResourceManager::CopyFile(fs::path source, fs::path destination) {
    if (!fs::exists(source))
        return false;

    if (destination.has_parent_path() && !fs::exists(destination.parent_path())) {
        fs::create_directories(destination.parent_path());
    }

    return fs::copy_file(source, destination, fs::copy_options::overwrite_existing);
}

bool ResourceManager::CopyDirectory(fs::path source, fs::path destination)
{
    if (!fs::exists(source))
        return false;

    if (destination.has_parent_path() && !fs::exists(destination.parent_path())) {
        fs::create_directories(destination.parent_path());
    }

    fs::copy(source, destination);

    return true;
}

bool ResourceManager::CopyDirectoryRecursive(fs::path source, fs::path destination)
{
    if (!fs::exists(source))
        return false;

    if (destination.has_parent_path() && !fs::exists(destination.parent_path())) {
        fs::create_directories(destination.parent_path());
    }

    fs::copy(source, destination, fs::copy_options::recursive);
 
    return true;
}

bool ResourceManager::MoveFile(fs::path source, fs::path destination) {

    if (!fs::exists(source))
        return false;

    if (destination.has_parent_path() && !fs::exists(destination.parent_path())) {
        fs::create_directories(destination.parent_path());
    }

    fs::rename(source, destination);
    return true;
}

bool ResourceManager::RenameFile(fs::path const& oldName, fs::path const& newName)
{
    return ResourceManager::MoveFile(oldName, newName);
}

//bool ResourceManager::WriteTextToFile(fs::path path, const std::string_view& text, std::ios_base::openmode opMode) {
//
//    std::ofstream file(path, opMode);
//
//    if (!file.is_open())
//        return false;
//
//    file << text;
//    file.close();
//    
//    return true;
//}
//
//bool ResourceManager::WriteTextToFile(fs::path path, const std::wstring_view& text, std::ios::openmode opMode)
//{
//
//    std::wofstream file(path, opMode);
//
//    if (!file.is_open())
//        return false;
//
//    file << text;
//    file.close();
//
//    return true;
//}

//std::string ResourceManager::ReadTextFromFile(fs::path path) {
//
//    std::ifstream file(path);
//
//    if (!file.is_open())
//        return "";
//
//    std::string allText = std::string(
//        std::istreambuf_iterator<char>(file),
//        std::istreambuf_iterator<char>()
//    );
//
//    file.close();
//
//    return allText;
//}


void ResourceManager::IterateOverAllProjectFiles(fs::path extension, std::function<void(fs::path)> f)
{
    for (auto& u : fs::recursive_directory_iterator(".")) {
        if (extension.empty() || u.path().extension() == extension) {
            f(u.path());
        }
    }
}

void ResourceManager::IterateOverAllProjectFiles(std::set<fs::path> extension, std::function<void(fs::path)> f)
{
    for (auto& u : fs::recursive_directory_iterator(".")) {
        if (extension.empty() || extension.contains(u.path().extension())) {
            f(u.path());
        }
    }
}

fs::directory_iterator ResourceManager::DirectoryIterator(const fs::path& path) {
    return fs::directory_iterator(path);
}

fs::recursive_directory_iterator ResourceManager::DirectoryRecursiveIterator(const fs::path& path) {
    return fs::recursive_directory_iterator(path);
}

#include <Windows.h>

void ResourceManager::AtomicFileWrite(const fs::path& fileName, std::function<void(std::ofstream&)> func) 
{
    if (fileName.has_parent_path() && !fs::exists(fileName.parent_path()))
        fs::create_directories(fileName.parent_path());

    // 1. Создание временного файла
    fs::path tempFileName = fileName;
    tempFileName.replace_extension(tempFileName.extension().wstring() + L".temp");

    std::ofstream file(tempFileName, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Не удалось открыть файл для записи");
    }

    // 2. заполнение, выгрузка, закрытие
    try {
        func(file);
    }
    catch (...) {
        file.close();
        fs::remove(tempFileName);
        return;
    }
    file.flush();
    file.close(); // Явное закрытие файла

    // 3. установка атрибута о полностью записанном файле
    {
        DWORD attrs = GetFileAttributesW(tempFileName.c_str());
        if (attrs == INVALID_FILE_ATTRIBUTES) {
            throw std::system_error(GetLastError(), std::system_category(), "GetFileAttributesW");
        }

        if (!SetFileAttributesW(tempFileName.c_str(), attrs | FILE_ATTRIBUTE_HIDDEN)) {
            throw std::system_error(GetLastError(), std::system_category(), "SetFileAttributesW");
        }
    }
    // 4. атомарное переименование файла
    fs::rename(tempFileName, fileName);

    // 5. возврат атрибутов
    {
        DWORD attrs = GetFileAttributesW(fileName.c_str());
        if (attrs == INVALID_FILE_ATTRIBUTES) {
            throw std::system_error(GetLastError(), std::system_category(), "GetFileAttributesW");
        }

        if (!SetFileAttributesW(fileName.c_str(), attrs & ~FILE_ATTRIBUTE_HIDDEN)) {
            throw std::system_error(GetLastError(), std::system_category(), "SetFileAttributesW");
        }
    }
}

void ResourceManager::AtomicFileReadEx(const fs::path& fileName, std::function<void(std::ifstream&)> func) {

    //if (fileName.has_parent_path() && !fs::exists(fileName.parent_path()))
    //    fs::create_directories(fileName.parent_path());

    fs::path tempFileName = fileName;
    tempFileName.replace_extension(tempFileName.extension().wstring() + L".temp");

    if (fs::exists(tempFileName)) {
        DWORD attrs = GetFileAttributesW(tempFileName.c_str());
        if (attrs == INVALID_FILE_ATTRIBUTES) {
            throw std::system_error(GetLastError(), std::system_category(), "GetFileAttributesW");
        }
        if (attrs & FILE_ATTRIBUTE_HIDDEN) {
            // 4. атомарное переименование файла
            fs::rename(tempFileName, fileName);

            // 5. возврат атрибутов
            {
                DWORD attrs = GetFileAttributesW(fileName.c_str());
                if (attrs == INVALID_FILE_ATTRIBUTES) {
                    throw std::system_error(GetLastError(), std::system_category(), "GetFileAttributesW");
                }

                if (!SetFileAttributesW(fileName.c_str(), attrs & ~FILE_ATTRIBUTE_HIDDEN)) {
                    throw std::system_error(GetLastError(), std::system_category(), "SetFileAttributesW");
                }
            }
        }
        else {
            fs::remove(tempFileName);
        }
    }

    if (fs::exists(fileName)) {
        std::ifstream f(fileName);
        if (f.is_open()) {
            func(f);
            f.close();
        }
    }
}

std::string ResourceManager::AtomicFileRead(const fs::path& fileName) {
    std::string allText;
    AtomicFileReadEx(fileName, [&](std::ifstream& f)
        {
            allText = std::string(
                std::istreambuf_iterator<char>(f),
                std::istreambuf_iterator<char>()
            );
        }
    );
    return allText;
}

void ResourceManager::SetProjectPath(const fs::path& path)
{
    fs::current_path(path);
}

void ResourceManager::DirectoryWatcherInit()
{
    if (directoryWatcher != nullptr) {
        directoryWatcher.reset();
    }
    directoryWatcher = std::make_shared<DirectoryWatcher>(fs::current_path(), Callback);
}

#include <Engine/Localization/Converter.hpp>

void ResourceManager::Callback(DirectoryWatcher::FileEventType action, const std::vector<std::filesystem::path>& name)
{

    std::string u8str = _to_ANSI(name[0].wstring());

    if (action == DirectoryWatcher::FileEventType::FILE_RENAMED) {
        std::string u8str2 = _to_ANSI(name[1].wstring());
        onFileSystemEdit(action, u8str, u8str2);
        //for (auto& u : onFileSystemEdit) { u(action, u8str, u8str2); }
        return;
    }
    onFileSystemEdit(action, u8str, "");
    //for (auto& u : onFileSystemEdit) { u(action, u8str, ""); }
}
//std::list<std::function<void(DirectoryWatcher::FileEventType, fs::path const&, fs::path const&)>>::iterator ResourceManager::AddCallbackOnFileSystemEdit(std::function<void(DirectoryWatcher::FileEventType, fs::path const&, fs::path const&)> f)
//{
//    onFileSystemEdit.emplace_front(f);
//    return onFileSystemEdit.begin();
//}
//
//void ResourceManager::EraseCallbackOnFileSystemEdit(std::list<std::function<void(DirectoryWatcher::FileEventType, fs::path const&, fs::path const&)>>::iterator it)
//{
//    onFileSystemEdit.erase(it);
//}
