#pragma once
#include <Engine/Serialization/Defines.hpp>
#include <unordered_map>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#ifndef BRIDGE_DLL

#ifdef BRIDGE_EXPORTS
#define BRIDGE_DLL __declspec(dllexport)

#else								 
#define BRIDGE_DLL __declspec(dllimport)
#endif

#endif

struct Type;
struct Object;

struct StaticClassInfo {
public:

    template<class T>
    static bool                       HasType() { return HasType(typeid(T).hash_code()); }
    static bool                       HasType(const size_t typeId);
    template<class T>
    static std::shared_ptr<StaticClassInfo> GetInfo() { return GetInfo(typeid(T).hash_code()); }
    static std::shared_ptr<StaticClassInfo> GetInfo(const size_t typeId);
    static std::shared_ptr<StaticClassInfo> GetInfo(std::shared_ptr<Object> obj);

    std::string   name       { "none" };
    std::string   file       { "none" };
    bool          isComponent{ false };

    std::vector<std::weak_ptr<StaticClassInfo>>  bases;
    std::vector<std::pair<std::string, std::function<Type(Object*)>>> methods;

    template<class T>
    void AddBase() {
        AddBase(GetInfo<T>());
    }

    void AddBase(const size_t typeId) {
        AddBase(GetInfo(typeId));
    }

    void AddBase(std::shared_ptr<StaticClassInfo> ptr) {
        bases.push_back(ptr);
    }

    static std::shared_ptr<StaticClassInfo> RegisterType(const size_t typeId);
    static void UnregisterType(const size_t typeId);
    StaticClassInfo() = default;
    StaticClassInfo(StaticClassInfo&&) = default;
    BRIDGE_DLL static std::unordered_map<size_t, std::shared_ptr<StaticClassInfo>> typeRegistry; // Class_Hash_Code: StaticClassInfo
private:
    StaticClassInfo(StaticClassInfo const&) = default;

};

struct Object
{
    Object() = default;
    virtual ~Object() = default;

    //static bool EqualTypes(const std::shared_ptr<Object> objA, const std::shared_ptr<Object> objB);
    //virtual bool EqualTypes(const std::shared_ptr<Object> obj) const;

    //virtual std::unordered_map<std::string, Type>& GetMembers() = 0;
    //virtual Type& GetMember(std::string name) = 0;

    virtual const size_t GetHashCode() const = 0;
    virtual const std::string GetTypeName() const = 0;
    // Вернет nullptr в случае невозможности создания объекта
    virtual std::shared_ptr<Object> New() const = 0;
    // Вернет nullptr в случае невозможности копирования объекта
    virtual std::shared_ptr<Object> Copy() const = 0;
    virtual std::shared_ptr<StaticClassInfo> GetStaticClassInfo() const = 0;

    //BRIDGE_DLL static std::unordered_map<size_t, std::unordered_map<std::string, Type>> membersRegistry;
};

struct StaticEnumInfo
{
    static StaticEnumInfo& RegisterNewEnum(size_t hash_code) {
        return membersRegistry[hash_code];
    }

    static void UnregisterEnum(size_t hash_code) {
        membersRegistry.erase(hash_code);
    }

    static StaticEnumInfo& GetEnum(size_t hash_code) {
        return membersRegistry[hash_code];
    }

    template<class T>
    static StaticEnumInfo& GetEnum() {
        return membersRegistry[typeid(T).hash_code()];
    }

    void RegisterPair(std::string key, size_t val) {
        original_keys.push_back(key);
        data_key_value[key] = val;
        data_value_key[val] = key;
    }

    std::string name{ "none" };
    std::unordered_map<std::string, size_t> data_key_value;
    std::unordered_map<size_t, std::string> data_value_key;
    std::list<std::string> original_keys;

    StaticEnumInfo() = default;
    StaticEnumInfo(StaticEnumInfo&&) = default;
    BRIDGE_DLL static std::unordered_map<size_t, StaticEnumInfo> membersRegistry;
private:
    StaticEnumInfo(StaticEnumInfo const&) = default;

};

