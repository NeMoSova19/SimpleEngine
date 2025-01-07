#include <Engine/Serialization/Type.hpp>

Type Type::null{};


Type TypeIterator::operator*() const
{
    return get();
}

Type TypeIterator::operator->() const
{
    return get();
}

TypeIterator::TypeIterator()
{
    it = nullptr;

    onDestroy = [&]() {};

    next = [&]() {};

    get = [&]() { return Type::null; };

    compare = [&](TypeIterator const& other) { return other.it == nullptr; };
}
