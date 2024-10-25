#include <Engine/MST/Type.hpp>
#include <Engine/MST/Object.hpp>
#include <memory>

std::shared_ptr<Type> Type::GetType(const size_t typeName) {
    auto it = typeRegistry.find(typeName);
    if (it != typeRegistry.end()) {
        return it->second;
    }
    return nullptr;
}

std::shared_ptr<Type> Type::GetType(std::shared_ptr<Object> obj)
{
    return GetType(obj->GetHashCode());
}

void Type::UnregisterType(const size_t typeId)
{
    if (!typeRegistry.contains(typeId)) return;
    typeRegistry.erase(typeId);
}

std::shared_ptr<Type> Type::RegisterType(const size_t typeId) {
    return typeRegistry[typeId] = std::shared_ptr<Type>(new Type);
}