#pragma once
#include <list>
#include <memory>
#include <string>
#include <functional>
#include <filesystem>
#include <deque>


#ifndef BRIDGE_DLL

#ifdef BRIDGE_EXPORTS
#define BRIDGE_DLL __declspec(dllexport)

#else								 
#define BRIDGE_DLL __declspec(dllimport)
#endif

#endif

struct Type;
struct Typer;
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

struct BRIDGE_DLL StaticPropertiesData {
    static const inline size_t _invalidPadding{ (size_t)-1 };

    StaticPropertiesData() = default;
    StaticPropertiesData(std::string name, std::function<void* (void*)> getPtr, Typer const* type)
        : name(name), getPtr(getPtr), type(type)
    {
    }
    StaticPropertiesData(std::string name, std::function<void* (void*)> getPtr, Typer const* type, std::shared_ptr<Function> _setter, std::shared_ptr<Function> _getter)
        : name(name), getPtr(getPtr), type(type)
    {
        this->type._getter = _getter;
        this->type._setter = _setter;
    }

    Type GetType(void* ptr);

    std::string name{ "none" };
    std::function<void* (void*)> getPtr; // было void* (Object*)
    TyperGS type;
};

struct BRIDGE_DLL StaticClassInfo : std::enable_shared_from_this<StaticClassInfo> {
public:

    template<class T>
    static bool                       HasType() { return HasType(typeid(T).hash_code()); }
    static bool                       HasType(const size_t typeId);
    
    template<class T>
    static std::shared_ptr<StaticClassInfo> GetInfo();
    static std::shared_ptr<StaticClassInfo> GetInfo(const size_t typeId);

    std::string   name{ "none" };
    fs::path      file{ "none" };
    fs::path      inspectorPathForComponent{ "custom/" };
    size_t        priority{ 0 };
    size_t        hash_code{ 0 };
    size_t        size_in_bytes{ 0 };
    bool          is_component{ false };

    std::vector<std::shared_ptr<StaticClassInfo>>  bases;
    std::list<StaticPropertiesData> properties;
    std::unordered_map<size_t, std::function<std::shared_ptr<void>(std::shared_ptr<void>)>> casts;
    std::function<std::shared_ptr<Component>(std::shared_ptr<void>)> try_cast_to_component;
    std::function<std::shared_ptr<void>(std::shared_ptr<Component>)> cast_to_derived_from_component;
    std::function<std::shared_ptr<void>()> make_new;

    std::unordered_map <std::string, std::shared_ptr<Function> > methods; // <-- methods
    std::function<void(Component*, std::string, size_t)> inspectorViewComponent;
    std::function<void(Type&, std::string, size_t)> inspectorView;
    std::function<void(Type&, std::string, size_t)> inspectorViewPtr;

    template<class Derived, class ...T>
    void AddBase() {
        (bases.push_back(GetInfo<T>()), ...);
        casts = {
            { typeid(T).hash_code(),
              [](std::shared_ptr<void> ptr) -> std::shared_ptr<void> {
                auto d = std::static_pointer_cast<Derived>(ptr);
                auto b = std::dynamic_pointer_cast<T>(d);
                return std::static_pointer_cast<void>(b);
            }
          }...
        };
    }

    template<class T>
    static std::shared_ptr<StaticClassInfo> RegisterType(fs::path file = "none");

    template<class T>
    static void UnregisterType()
    {
        GetTypeRegistry().erase(typeid(T).hash_code());
    }

    Type FindByName(std::shared_ptr<void> derived, std::string name);
    Type FindByPath(std::shared_ptr<void> derived, std::deque<std::string> path);
    static bool FindTypeWithSetter(std::shared_ptr<StaticClassInfo>& sci, std::shared_ptr<void>& derived, std::deque<std::string>& path, Type& retType);

    StaticClassInfo(StaticClassInfo&&) = delete;
    StaticClassInfo(StaticClassInfo const&) = delete;
    StaticClassInfo& operator = (StaticClassInfo&&) = delete;
    StaticClassInfo& operator = (StaticClassInfo const&) = delete;

    static std::unordered_map<size_t, std::shared_ptr<StaticClassInfo>>& GetTypeRegistry();
private:
    StaticClassInfo() = default;

    template<class T>
    static std::string BeautifulName() {
        std::string rawType = typeid(T).name();
        if (rawType.starts_with("class")) {
            return rawType.substr(6);
        }
        if (rawType.starts_with("struct")) {
            return rawType.substr(7);
        }
        return rawType;
    }
};




