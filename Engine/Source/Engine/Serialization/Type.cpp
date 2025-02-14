#include <Engine/Serialization/Type.hpp>
#include <Engine/Serialization/Function.hpp>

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

Type& Type::SetSetter(Function func)
{
    _setter = [func]() -> Function {return func; };
    return *this;
}

Function Type::GetSetter()
{
    if (_setter) return _setter();
    return Function();
}

bool Type::HasSetter()
{
    if (_setter) return true;
    return false;
}

Type Type::CallSetter(std::list<Type> args)
{
    return _setter()(args);
}
