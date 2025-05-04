#include <Engine/Serialization/StaticClassInfo.hpp>

#ifdef BRIDGE_EXPORTS

std::unordered_map<size_t, std::shared_ptr<StaticClassInfo>> StaticClassInfo::typeRegistry{};

#else

#include <Engine/Serialization/Object.hpp>

bool StaticClassInfo::HasType(const size_t typeName) {
    return typeRegistry.contains(typeName);
}

std::shared_ptr<StaticClassInfo> StaticClassInfo::GetInfo(const size_t typeName) {
    if (!typeRegistry.contains(typeName)) return nullptr;
    return typeRegistry[typeName];
}

std::shared_ptr<StaticClassInfo> StaticClassInfo::GetInfo(std::shared_ptr<Object> obj)
{
    return GetInfo(obj->GetHashCode());
}

void StaticClassInfo::UnregisterType(const size_t typeId)
{
    if (!typeRegistry.contains(typeId)) return;
    typeRegistry.erase(typeId);
}

std::shared_ptr<StaticClassInfo> StaticClassInfo::RegisterType(const size_t typeId) {
    return (typeRegistry[typeId] = std::make_shared<StaticClassInfo>());
}

#include <Engine/Serialization/Type.hpp>

Type StaticPropertiesData::GetType(Object* ptr)
{
    return Type(getPtr(ptr), type);
}

#endif

