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

Type StaticPropertiesData::GetType(void* ptr)
{
    return Type(getPtr(ptr), type);
}

#endif
