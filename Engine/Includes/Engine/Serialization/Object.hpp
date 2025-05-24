#pragma once
#include <Engine/Serialization/Defines.hpp>
#include <Engine/FileManager/FileManager.hpp>
#include <Engine/Core/UniqueID.hpp>
#include <nlohmann/json.hpp>
#include <unordered_map>
#include <filesystem>
#include <fstream>
#include <string>
#include <memory>
#include <map>

#ifndef BRIDGE_DLL

#ifdef BRIDGE_EXPORTS
#define BRIDGE_DLL __declspec(dllexport)

#else								 
#define BRIDGE_DLL __declspec(dllimport)
#endif

#endif

struct Type;
struct Function;
struct Component;
struct FileObject;
struct StaticClassInfo;
namespace fs = std::filesystem;
using Json = nlohmann::json;

template<class T>
concept FileObjectBased = std::is_base_of_v<FileObject, T>;

/*
SharedObject_                 // для получения умного указателя
SharedObject_ -> FileObject   // для получения умного указателя объектов из файлов
SharedObject_ -> UUIDObject   // для получения умного указателя объектов по uuid

UUIDObject -> Component
UUIDObject -> GameObject
*/

struct SharedObject_ : std::enable_shared_from_this<SharedObject_> {
    SharedObject_() = default;
    virtual ~SharedObject_() = default;

    std::shared_ptr<SharedObject_> GetSharedPtr();
    template<class T>
    std::shared_ptr<T> GetSharedPtr() {
        return std::dynamic_pointer_cast<T>(shared_from_this());
        //try {
        //}
        //catch (...) {
        //    
        //    //return std::shared_ptr<T>(dynamic_cast<T*>(this), [](T*) {});
        //}
    }
};

//struct Object
//{
//    // Запрет создания объектов через new
//    //static void* operator new(size_t size) = delete;
//    //static void operator delete(void* ptr) = delete;
//
//    virtual ~Object() = default;
//
//    virtual const size_t GetHashCode() const;
//    virtual const std::string GetTypeName() const;
//    virtual std::shared_ptr<Object> New() const;
//    virtual std::shared_ptr<Object> Copy() const;
//    virtual std::shared_ptr<StaticClassInfo> GetStaticClassInfo() const;
//
//    const static size_t GetHashCode_();
//    const static std::string GetTypeName_();
//    static std::shared_ptr<Object> New_();
//    //template<class ...Args> 
//    //static std::shared_ptr<Object> New_(Args... args) {
//    //    if constexpr (std::is_constructible_v<Object, Args...>) {
//    //        return std::shared_ptr<Object>(new Object(args...));
//    //    } return nullptr;
//    //}
//
//private:
//    static inline struct _ {
//        _();
//        ~_();
//    } __init_class__;
//
//};

#include <iostream>

struct FileObject : public virtual SharedObject_
{
    FileObject() = default; 
    virtual ~FileObject() = default;

    template<class FileObjectBased>
    static std::shared_ptr<FileObjectBased> LoadFileObject(fs::path pathToFile)
    {
        pathToFile = fs::canonical(pathToFile);

        if (pathToFile.empty()) return nullptr;
        if (!fs::exists(pathToFile)) return nullptr;

        if (objects.contains(pathToFile) && !objects[pathToFile].expired()) {
            return std::dynamic_pointer_cast<FileObjectBased>(objects[pathToFile].lock());
        }

        auto obj = FileObjectBased::Create(); // std::make_shared<FileObjectBased>();
        objects[pathToFile] = obj;
        obj->path = pathToFile;
        std::dynamic_pointer_cast<FileObject>(obj)->LoadFromFile();

        //std::string text = ResourceManager::AtomicFileRead(pathToFile);
        //Json data;
        //try {
        //    data = Json::parse(text);
        //    std::cout << "Json data successful parse\n";
        //}
        //catch (...) {
        //    std::cout << "Json data failure parse\n";
        //    std::dynamic_pointer_cast<FileObject>(obj)->LoadFromFile();
        //}

        return obj;
    }
    void SaveFileObject();

    fs::path GetPath() const;
    static std::unordered_map<fs::path, std::weak_ptr<FileObject>> const& GetFileObjects();
    static void SaveAllFileObjects();

protected:

    virtual void LoadFromFile() = 0;
    virtual void SaveToFile() = 0;

private:
    fs::path path;

    static inline std::unordered_map<fs::path, std::weak_ptr<FileObject>> objects;
};

//struct SharedObject : SharedObject_
//{
//    SharedObject();
//
//    SharedObject(SharedObject const& other);
//
//    SharedObject(SharedObject&& other) noexcept;
//
//    virtual ~SharedObject();
//
//    SharedObject& operator = (SharedObject const& other);
//    SharedObject& operator = (SharedObject&& other) noexcept;
//
//    static bool HasObjectByUUID(std::string uuid);
//    static std::shared_ptr<SharedObject> GetObjectByUUID(std::string uuid);
//    template<class T>
//    static std::shared_ptr<T> GetObjectByUUID(std::string uuid)
//    {
//        if (objects.contains(uuid))
//        {
//            return objects[uuid]->GetSharedPtr<T>();
//        }
//        return nullptr;
//    }
//
//    virtual void SetUUID(std::string const& uuid);
//    std::string GetUUID();
//    static std::unordered_map<std::string, SharedObject*> GetAllObjects() { return objects; }
//    
//private:
//    std::string uuid;
//    static inline std::unordered_map<std::string, SharedObject*> objects;
//};


struct UUIDObject : SharedObject_
{
    UUIDObject();

    UUIDObject(UUIDObject const& other);

    UUIDObject(UUIDObject&& other) noexcept;

    virtual ~UUIDObject();

    UUIDObject& operator = (UUIDObject const& other);
    UUIDObject& operator = (UUIDObject&& other) noexcept;

    static bool HasObjectByUUID(std::string uuid);
    static std::shared_ptr<UUIDObject> GetObjectByUUID(std::string uuid);
    template<class T>
    static std::shared_ptr<T> GetObjectByUUID(std::string uuid)
    {
        if (objects.contains(uuid))
        {
            return objects[uuid]->GetSharedPtr<T>();
        }
        return nullptr;
    }

    virtual void SetUUID(std::string const& uuid);
    std::string GetUUID();
    static std::unordered_map<std::string, UUIDObject*> GetAllObjects() { return objects; }

private:
    std::string uuid;
    static inline std::unordered_map<std::string, UUIDObject*> objects;
};

