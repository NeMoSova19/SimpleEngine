#pragma once
#include <filesystem>
#include <unordered_map>

class Resource {
public:
    virtual ~Resource() = default;

    // сделать чтобы Load возвращал bool - прошла ли загрузка успешно
    virtual void Load(const std::filesystem::path& path) = 0;

    // сделать чтобы Save возвращал bool - прошло ли сохранение успешно
    virtual void Save(const std::filesystem::path& path) = 0;

    virtual void Release() = 0;

    //virtual std::shared_ptr<Resource> Clone() const = 0; 


    template <class T>
    static std::shared_ptr<T> Create(const std::filesystem::path& path) {
        if (resourceStorage.contains(path) and !resourceStorage[path].expired()) {
            return std::dynamic_pointer_cast<T>(resourceStorage[path].lock());
        }
        std::shared_ptr<T> newResource = std::make_shared<T>();
        resourceStorage[path] = newResource;
        newResource->Load(path);
        return newResource;
    }
private:
    static inline std::unordered_map<std::filesystem::path, std::weak_ptr<Resource>> resourceStorage;
};