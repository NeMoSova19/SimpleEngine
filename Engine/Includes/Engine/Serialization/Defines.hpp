#pragma once

//#define CLASSREGISTER1(__type) \
//public: \
//    const size_t GetHashCode() const override { return GetHashCode_(); } \
//    const std::string GetTypeName() const override { return GetTypeName_(); } \
//    std::shared_ptr<StaticClassInfo> GetStaticClassInfo() const override { return StaticClassInfo::GetInfo(GetHashCode_()); } \
//    std::shared_ptr<Object> New() const override { return New_(); } \
//    std::shared_ptr<Object> Copy() const override { \
//        /*if constexpr (std::is_copy_constructible_v<__type>) { \
//            return (new __type(*dynamic_cast<const __type*>(this)))->GetMySharedPtr<__type>(); \
//        }*/ \
//        return nullptr; \
//    } \
//    const static size_t GetHashCode_() { \
//        const static size_t __hash__code__ = typeid(__type).hash_code(); \
//        return __hash__code__; \
//    } \
//    const static std::string GetTypeName_() \
//    { \
//        const static std::string __class__name__ = \
//            []() \
//            { \
//                std::string rawType = typeid(__type).name(); \
//                if (rawType.starts_with("class")) { \
//                    return rawType.substr(6); \
//                } \
//                if (rawType.starts_with("struct")) { \
//                    return rawType.substr(7); \
//                } \
//                return rawType; \
//            }(); \
//        return __class__name__; \
//    } \
//    static std::shared_ptr<__type> New_() \
//    { \
//        if constexpr (std::is_constructible_v<__type>) { \
//            return std::make_shared<__type>(); \
//        } \
//        return nullptr; \
//    } \
//    /*template<class ...Args> \
//    static std::shared_ptr<__type> New_(Args... args) \
//    { \
//        if constexpr (std::is_constructible_v<__type, Args...>) { \
//            return std::make_shared<__type>(args...); \
//        } \
//        return nullptr; \
//    }*/ \
//private: \
//    static inline \
//        struct _ { \
//        _() { \
//            std::shared_ptr<StaticClassInfo> type = StaticClassInfo::RegisterType(GetHashCode_()); \
//            type->name = GetTypeName_(); \
//            type->Make = [](){return New_();}; \
//            type->file = __FILE__; \
//            type->isComponent = std::is_base_of_v<Component, __type> & !std::is_same_v<Component, __type>;
//
//#define CLASSREGISTER2() \
//        } \
//        ~_() { \
//            StaticClassInfo::UnregisterType(GetHashCode_()); \
//        } \
//    } __init_class__;
//
//#define DEFINEVAR(_type, _name) type->properties.emplace_back(#_name, [](Object* ptr){return (void*)&(dynamic_cast<_type*>(ptr)->_name);}, &Typer::Get<decltype(_name)>());
////#define DEFINEVAR(_type, _name) type->properties.emplace_back(#_name, [](Object* ptr){return ::Type::GetType(dynamic_cast<_type*>(ptr)->_name);});
////#define DEFINEVARSETTER(_type, _name, _setter) type->properties.emplace_back(#_name, [](Object* ptr){return ::Type::GetType(dynamic_cast<_type*>(ptr)->_name).SetSetter(ptr->GetStaticClassInfo()->methods[#_setter](ptr));});
//#define DEFINEVARSETTER(_type, _name, _setter) type->properties.emplace_back(#_name, [](Object* ptr){return (void*)&(dynamic_cast<_type*>(ptr)->_name);}, &Typer::Get<decltype(_name)>(), type->methods[#_setter], nullptr);
//#define DEFINEVARGETTER(_type, _name, _getter) type->properties.emplace_back(#_name, [](Object* ptr){return (void*)&(dynamic_cast<_type*>(ptr)->_name);}, &Typer::Get<decltype(_name)>(), nullptr, type->methods[#_getter]);
//#define DEFINEVARSETTERGETTER(_type, _name, _setter, _getter) type->properties.emplace_back(#_name, [](Object* ptr){return (void*)&(dynamic_cast<_type*>(ptr)->_name);}, &Typer::Get<decltype(_name)>(), type->methods[#_setter], type->methods[#_getter]);
//#define DEFINESTATICVARSETTERGETTER(_type, _name, _setter, _getter) type->properties.emplace_back(#_name, [](Object* ptr){return (void*)&_name;}, &Typer::Get<decltype(_name)>(), type->methods[#_setter], type->methods[#_getter]);
////#define DEFINEVARSETTERGETTER(_type, _name, _setter, _getter) type->properties.emplace_back(#_name, [](Object* ptr){return ::Type::GetType(dynamic_cast<_type*>(ptr)->_name).SetSetter(ptr->GetStaticClassInfo()->methods[#_setter](ptr)).SetGetter(ptr->GetStaticClassInfo()->methods[#_getter](ptr));});
//#define DEFINESTATICVAR(_name) type->properties.emplace_back(#_name, [](Object* ptr){return (void*)&_name;}, &Typer::Get<decltype(_name)>());
////#define DEFINESTATICVAR(_name) type->properties.emplace_back(#_name, [](Object* ptr){return ::Type::GetType(_name);});
//#define PATHCOMPONENT(_val) type->pathToComponent = _val;

#define PRIORITY(_val)				type->priority = (size_t)_val;
#define DEFINEMETHOD(_type, _name)	type->methods[#_name] = ::Function::GetFunctionWithoutClass(&_type::_name);

#define DEFINEVAR(_type, _name)                                     type->properties.emplace_back(#_name, [](void* ptr){return (void*)&(static_cast<_type*>(ptr)->_name);}, &Typer::Get<decltype(_name)>());
#define DEFINEVARSETTER(_type, _name, _setter)                      type->properties.emplace_back(#_name, [](void* ptr){return (void*)&(static_cast<_type*>(ptr)->_name);}, &Typer::Get<decltype(_name)>(), type->methods[#_setter], nullptr);
#define DEFINEVARGETTER(_type, _name, _getter)                      type->properties.emplace_back(#_name, [](void* ptr){return (void*)&(static_cast<_type*>(ptr)->_name);}, &Typer::Get<decltype(_name)>(), nullptr, type->methods[#_getter]);
#define DEFINEVARSETTERGETTER(_type, _name, _setter, _getter)       type->properties.emplace_back(#_name, [](void* ptr){return (void*)&(static_cast<_type*>(ptr)->_name);}, &Typer::Get<decltype(_name)>(), type->methods[#_setter], type->methods[#_getter]);
#define DEFINESTATICVARSETTERGETTER(_type, _name, _setter, _getter) type->properties.emplace_back(#_name, [](void* ptr){return (void*)&_name;}, &Typer::Get<decltype(_name)>(), type->methods[#_setter], type->methods[#_getter]);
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


#define EMPTYCLASSREGISTER(_type) CLASSREGISTER1(_type) CLASSREGISTER2(_type)