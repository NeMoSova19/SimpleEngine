#pragma once
#include <list>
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
struct Typer;
struct Object;
struct Function;
struct Component;
namespace fs = std::filesystem;


struct TyperGS {
    TyperGS(Typer const* type)
        : type(type)
    {
    }

    Typer const* type{ nullptr };
    std::shared_ptr<Function> _getter;
    std::shared_ptr<Function> _setter;
};

struct StaticPropertiesData {
    static const inline size_t _invalidPadding{ (size_t)-1 };

    StaticPropertiesData() = default;
    StaticPropertiesData(std::string name, std::function<void* (Object*)> getPtr, Typer const* type)
        : name(name), getPtr(getPtr), type(type)
    {
    }
    StaticPropertiesData(std::string name, std::function<void* (Object*)> getPtr, Typer const* type, std::shared_ptr<Function> _setter, std::shared_ptr<Function> _getter)
        : name(name), getPtr(getPtr), type(type)
    {
        this->type._getter = _getter;
        this->type._setter = _setter;
    }

    Type GetType(Object* ptr);

    std::string name{ "none" };
    std::function<void* (Object*)> getPtr;
    TyperGS type;
};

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
    std::list<StaticPropertiesData> properties;
    //std::vector<std::pair<std::string, std::function<Type(Object*)>>> properties;  // <-- properties
    std::unordered_map < std::string, std::shared_ptr<Function> > methods; // <-- methods
    std::function<void(Component*, std::string, size_t)> inspectorViewComponent;
    std::function<void(Type&, std::string, size_t)> inspectorView;
    std::function<void(Type&, std::string, size_t)> inspectorViewPtr;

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