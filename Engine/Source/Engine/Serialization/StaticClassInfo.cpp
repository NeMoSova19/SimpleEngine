#include <Engine/Serialization/StaticClassInfo.hpp>

#ifdef BRIDGE_EXPORTS

std::unordered_map<size_t, std::shared_ptr<StaticClassInfo>>& StaticClassInfo::GetTypeRegistry()
{
    static std::unordered_map<size_t, std::shared_ptr<StaticClassInfo>> registry;
    return registry;
}

#else

//#include <Engine/Serialization/Object.hpp>

bool StaticClassInfo::HasType(const size_t typeId)
{
    return GetTypeRegistry().contains(typeId);
}

std::shared_ptr<StaticClassInfo> StaticClassInfo::GetInfo(const size_t typeId)
{
    auto& registry = GetTypeRegistry();
    if (!registry.contains(typeId)) return nullptr;
    return registry[typeId];
}

#include <Engine/Serialization/Type.hpp>
#include <deque>

Type StaticPropertiesData::GetType(void* ptr)
{
    return Type(getPtr(ptr), type);
}

bool RecursiveVisitStaticClassInfo(std::shared_ptr<void> ptr, std::shared_ptr<StaticClassInfo> const& root, std::function<bool(std::shared_ptr<void>, std::shared_ptr<StaticClassInfo>)> func) {
    if (func(ptr, root)) return true;
    for (auto& u : root->bases) {
        if (RecursiveVisitStaticClassInfo(root->casts[u->hash_code](ptr), u, func)) return true;
    }
    return false;
}

Type StaticClassInfo::FindByName(std::shared_ptr<void> derived, std::string name)
{
    Type t;
    if (RecursiveVisitStaticClassInfo(derived, shared_from_this(),
        [&t, name](std::shared_ptr<void> ptr, std::shared_ptr<StaticClassInfo> sci)
        {
            for (auto& p : sci->properties) {
                if (p.name == name) {
                    t = p.GetType(ptr.get());
                    return true;
                }
            }
            return false;
        })) 
    {
        return t;
    }
    return Type::null;
}

Type StaticClassInfo::FindByPath(std::shared_ptr<void> derived, std::deque<std::string> path)
{
    std::shared_ptr<StaticClassInfo> sci = shared_from_this();
    Type t = Type::null;

    while (!path.empty())
    {
        std::string name = path.front();
        path.pop_front();
        t = sci->FindByName(derived, name);

        sci = StaticClassInfo::GetInfo(t.type->hash_code);
        derived = std::shared_ptr<void>(t.ptr, [](void*) {});
    }

    return t;
}

bool StaticClassInfo::FindTypeWithSetter(std::shared_ptr<StaticClassInfo>& sci, std::shared_ptr<void>& derived, std::deque<std::string>& retPath, Type& retType)
{
    while (!retPath.empty())
    {
        std::string name = retPath.front();
        retPath.pop_front();
        Type t = sci->FindByName(derived, name);

        retType = t;
        if (t._setter) {
            return true;
        }

        sci = StaticClassInfo::GetInfo(t.type->hash_code);
        derived = std::shared_ptr<void>(t.ptr, [](void*) {});
    }
    return false;
}

#endif
