#pragma once

// Склеиваем идентификаторы в один
#define CONCAT(a, b, c) CONCAT_IMPL(a, b, c)
#define CONCAT_IMPL(a, b, c) a##b##c

// Преобразуем идентификатор в строку
#define STRINGIFY(x) STRINGIFY_IMPL(x)
#define STRINGIFY_IMPL(x) #x

#define PRIORITY(_val)				type->priority = (size_t)_val;
#define PATHFORCOMPONENT(_path)     type->inspectorPathForComponent = _path;
//#define DEFINEMETHOD(_type, _name)	type->methods[#_typ.e + #_name] = ::Function::GetFunction(&_type::_name);
#define DEFINEMETHOD(_type, _name)	type->methods[#_type"::"#_name] = ::Function::GetFunction(&_type::_name);

#define DEFINEVAR(_type, _name)                                     type->properties.emplace_back(#_name, [](void* ptr){return (void*)&(static_cast<_type*>(ptr)->_name);}, &Typer::Get<decltype(_name)>());
#define DEFINEVARSETTER(_type, _name, _setter)                      type->properties.emplace_back(#_name, [](void* ptr){return (void*)&(static_cast<_type*>(ptr)->_name);}, &Typer::Get<decltype(_name)>(), type->methods[#_type"::"#_setter], nullptr);
#define DEFINEVARGETTER(_type, _name, _getter)                      type->properties.emplace_back(#_name, [](void* ptr){return (void*)&(static_cast<_type*>(ptr)->_name);}, &Typer::Get<decltype(_name)>(), nullptr, type->methods[#_type"::"#_getter]);
#define DEFINEVARSETTERGETTER(_type, _name, _setter, _getter)       type->properties.emplace_back(#_name, [](void* ptr){return (void*)&(static_cast<_type*>(ptr)->_name);}, &Typer::Get<decltype(_name)>(), type->methods[#_type"::"#_setter], type->methods[#_type"::"#_getter]);
#define DEFINESTATICVARSETTERGETTER(_type, _name, _setter, _getter) type->properties.emplace_back(#_name, [](void* ptr){return (void*)&_name;}, &Typer::Get<decltype(_name)>(), type->methods[#_type"::"#_setter], type->methods[#_type"::"#_getter]);
#define DEFINESTATICVAR(_name)                                      type->properties.emplace_back(#_name, [](void* ptr){return (void*)&_name;}, &Typer::Get<decltype(_name)>());

#define CLASSREGISTER1(_type) \
private: \
	static inline struct _ \
	{ \
		_() \
		{ \
			auto type = StaticClassInfo::RegisterType<_type>(__FILEW__);

#define ADDBASES(...) type->AddBase<__VA_ARGS__>();

#define CLASSREGISTER2(_type) \
		} \
		~_() \
		{ \
			StaticClassInfo::UnregisterType<_type>(); \
		} \
	} __init_class__;


#define ENUMREGISTER1(_type, _name) \
struct __ENUM_DEFINED_STRUCT_##_name \
{ \
private: \
    static inline \
    struct _ { \
_() { \
        auto& type = StaticEnumInfo::RegisterNewEnum(typeid(_type).hash_code()); \
        type.name = typeid(_type).name(); \
        type.name = type.name.substr(5);


#define ENUMREGISTER2(_name) \
} \
~_() { \
        StaticEnumInfo::UnregisterEnum(typeid(_name).hash_code()); \
    } \
} __init_class__; \
};

#define ENUMVARREGISTER(_base, _name) \
type.RegisterPair(#_name, (size_t)_base::_name);


#define EMPTYCLASSREGISTER(_type) CLASSREGISTER1(_type) PATHFORCOMPONENT("hidden/") CLASSREGISTER2(_type)