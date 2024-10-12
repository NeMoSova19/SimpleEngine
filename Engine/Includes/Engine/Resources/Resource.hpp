#pragma once
#include <filesystem>
#include <unordered_map>

class Resource {
public:
    virtual ~Resource() = default;

    virtual void Load(const std::filesystem::path& path) = 0;
    virtual void Save(const std::filesystem::path& path) = 0;
    virtual void Release() = 0;
    virtual std::shared_ptr<Resource> Clone() const = 0; // Метод для копирования ресурса

    static inline std::unordered_map<std::filesystem::path, std::shared_ptr<Resource>> resourceStorage;


    template <class T>
    static std::shared_ptr<T> Create(const std::filesystem::path& path) {
        //fs::path hardLinkDir = R"(external\local-path)";
        //if (!fs::exists(hardLinkDir)) {
        //    fs::create_directories(hardLinkDir);
        //}

        //fs::create_hard_link(path, hardLink);


        //fs::path canonicalPath = fs::(hardLink);
        //std::cout << "Canonical path: " << canonicalPath << std::endl;

        std::shared_ptr<T> newResource = std::make_shared<T>();
        //resourceStorage[hardLink] = newResource;
        newResource->Load(path);
        return newResource;
    }
};