#pragma once
#include <filesystem>
#include <unordered_map>

class Resource {
public:
    virtual ~Resource() = default;

private:
    virtual bool Load(const std::filesystem::path& path) = 0;

    // сделать этот метод обычным для каждого класса где он требуется (мб вообще нигде не требуется XD)
    virtual bool Save(const std::filesystem::path& path) = 0;

    // надо
    //virtual std::shared_ptr<Resource> Clone() const = 0; 

public:
    template <class T>
    static std::shared_ptr<T> Create(const std::filesystem::path& path) {
        //if (resourceStorage.contains(path) and !resourceStorage[path].expired()) {
        //    return std::dynamic_pointer_cast<T>(resourceStorage[path].lock());
        //}
        std::shared_ptr<Resource> newResource = std::make_shared<T>();
        resourceStorage[path] = newResource;
        newResource->Load(path);
        return std::dynamic_pointer_cast<T>(newResource);
    }
private:
    static inline std::unordered_map<std::filesystem::path, std::weak_ptr<Resource>> resourceStorage;
};