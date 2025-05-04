#include <Engine/Serialization/Type.hpp>
#include <Engine/Serialization/Function.hpp>

Type Type::null{};


//Type TypeIterator::operator*() const
//{
//    return get();
//}
//
//Type TypeIterator::operator->() const
//{
//    return get();
//}
//
//TypeIterator::TypeIterator()
//{
//    it = nullptr;
//
//    onDestroy = [&]() {};
//
//    next = [&]() {};
//
//    get = [&]() { return Type::null; };
//
//    compare = [&](TypeIterator const& other) { return other.it == nullptr; };
//}

//Type& Type::SetGetter(Function func)
//{
//    _getter = [func]() -> Function {return func; };
//    return *this;
//}
//
//Function Type::GetGetter()
//{
//    if (_getter) return _getter();
//    return Function();
//}
//
//bool Type::HasGetter()
//{
//    if (_getter) return true;
//    return false;
//}
//
//Type& Type::SetSetter(Function func)
//{
//    _setter = [func]() -> Function {return func; };
//    return *this;
//}
//
//Function Type::GetSetter()
//{
//    if (_setter) return _setter();
//    return Function();
//}
//
//bool Type::HasSetter()
//{
//    if (_setter) return true;
//    return false;
//}
//
//Type Type::CallSetter(std::list<Type> args)
//{
//    return _setter()(args);
//}
//
//Type Type::CallGetter()
//{
//    return _getter()({});
//}

Type& Type::SetSetter(std::shared_ptr<Function> setter)
{
    this->_setter = setter;
    return *this;
}

Type& Type::SetGetter(std::shared_ptr<Function> getter)
{
    this->_getter = getter;
    return *this;
}
