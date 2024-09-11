#include <Engine/MST/SVariable.hpp>
#include <Engine/MST/Iterator.hpp>
#include <Engine/MST/Bridge.hpp>

Iter SVariable::begin()
{
    return get_begin();
}

Iter SVariable::end()
{
    return get_end();;
}


std::string SVariable::GetEnumValue(size_t id, size_t key)
{
    return Bridge::enumTable[id].GetKeyValueMap[key];
}