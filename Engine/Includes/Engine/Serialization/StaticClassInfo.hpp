#pragma once
#include <memory>
#include <string>
#include <functional>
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
namespace fs = std::filesystem;

struct StaticClassInfo {
public:

    template<class T>
    static bool                       HasType() { return HasType(typeid(T).hash_code()); }
    static bool                       HasType(const size_t typeId);
    template<class T>
    static std::shared_ptr<StaticClassInfo> GetInfo() { return GetInfo(typeid(T).hash_code()); }
    static std::shared_ptr<StaticClassInfo> GetInfo(const size_t typeId);
    static std::shared_ptr<StaticClassInfo> GetInfo(std::shared_ptr<Object> obj);

    std::string   name{ "none" };
    std::string   file{ "none" };
    bool          isComponent{ false };
    size_t        priorityComponent{ 0 };
    fs::path      pathToComponent{};

    std::function<std::shared_ptr<Object>()> Make{ []() {return nullptr; } };
    std::vector<std::weak_ptr<StaticClassInfo>>  bases;
    std::vector<std::pair<std::string, std::function<Type(Object*)>>> methods;  // <-- properties
    std::unordered_map<std::string, std::function<Function(Object*)>> methods2; // <-- methods
    std::function<void(Object*, std::string, size_t)> inspectorView;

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