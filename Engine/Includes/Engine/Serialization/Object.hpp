#pragma once
#include <Engine/System/UniqueID.hpp>
#include <Engine/Serialization/Defines.hpp>
#include <map>
#include <unordered_map>
#include <string>
#include <memory>
#include <filesystem>

#ifndef BRIDGE_DLL

#ifdef BRIDGE_EXPORTS
#define BRIDGE_DLL __declspec(dllexport)

#else								 
#define BRIDGE_DLL __declspec(dllimport)
#endif

#endif

struct Type;
struct Object;
struct Function;
struct Component;
struct StaticClassInfo;
namespace fs = std::filesystem;


struct Object : std::enable_shared_from_this<Object>
{
    // Запрет создания объектов через new
    //static void* operator new(size_t size) = delete;
    //static void operator delete(void* ptr) = delete;

    Object();

    Object(Object const& other);

    Object(Object&& other) noexcept;

    virtual ~Object();

    Object& operator = (Object const& other);
    Object& operator = (Object && other) noexcept;


    std::shared_ptr<Object> GetSharedPtr();
    template<class T>
    std::shared_ptr<T> GetSharedPtr() {
        try {
            return std::dynamic_pointer_cast<T>(shared_from_this());
        }
        catch (...) {
            return std::shared_ptr<T>(static_cast<T*>(this), [](T*) {});
        }
    }

    static std::shared_ptr<Object> GetObjectByUUID(std::string uuid);
    template<class T>
    static std::shared_ptr<T> GetObjectByUUID(std::string uuid)
    {
        //if (objects.contains(uuid))
        //{
        //    return objects[uuid]->GetSharedPtr<T>();
        //}
        return nullptr;
    }

    virtual void SetUUID(std::string const& uuid);
    std::string GetUUID();
    static std::unordered_map<std::string, Object*> GetAllAbjects() { return {}; }


    virtual const size_t GetHashCode() const;
    virtual const std::string GetTypeName() const;
    virtual std::shared_ptr<Object> New() const;
    virtual std::shared_ptr<Object> Copy() const;
    virtual std::shared_ptr<StaticClassInfo> GetStaticClassInfo() const;

    const static size_t GetHashCode_();
    const static std::string GetTypeName_();
    static std::shared_ptr<Object> New_();
    //template<class ...Args> 
    //static std::shared_ptr<Object> New_(Args... args) {
    //    if constexpr (std::is_constructible_v<Object, Args...>) {
    //        return std::shared_ptr<Object>(new Object(args...));
    //    } return nullptr;
    //}

private: 
    static inline struct _ {
        _();
        ~_();
    } __init_class__;

    std::string uuid;
    //static inline std::unordered_map<std::string, Object*> objects;
};