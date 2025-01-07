#include <Engine/Serialization/Object.hpp>
#include <Engine/Serialization/Type.hpp>

std::unordered_map<size_t, std::shared_ptr<StaticClassInfo>> StaticClassInfo::typeRegistry{};

std::unordered_map<size_t, StaticEnumInfo> StaticEnumInfo::membersRegistry{};