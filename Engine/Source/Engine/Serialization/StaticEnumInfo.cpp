#include <Engine/Serialization/StaticEnumInfo.hpp>

#ifdef BRIDGE_EXPORTS
std::unordered_map<size_t, StaticEnumInfo> StaticEnumInfo::membersRegistry{};
#else

#endif