#pragma once

//#define CLASSREGISTER0(__type) \
//public: \
//    virtual const size_t GetHashCode() const { return GetHashCode_(); } \
//    virtual const std::string GetTypeName() const { return GetTypeName_(); } \
//    virtual std::shared_ptr<StaticClassInfo> GetStaticClassInfo() const { return StaticClassInfo::GetInfo(GetHashCode_()); } \
//    virtual std::shared_ptr<Object> New() const { return New_(); } \
//    virtual std::shared_ptr<Object> Copy() const { \
//        if constexpr (std::is_copy_constructible_v<__type>) { \
//            return (new __type(*dynamic_cast<const __type*>(this)))->GetMySharedPtr<__type>(); \
//        } \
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
//                std::stringstream ss(rawType); \
//                std::string lastWord = "", word; \
//                while (ss >> word) { \
//                    lastWord = word; \
//                } \
//                return lastWord; \
//            }(); \
//        return __class__name__; \
//    } \
//    static std::shared_ptr<__type> New_() \
//    { \
//        if constexpr (std::is_constructible_v<__type>) { \
//            return (new __type)->GetMySharedPtr<__type>(); \
//        } \
//        return nullptr; \
//    } \
//    template<class ...Args> \
//    static std::shared_ptr<__type> New_(Args... args) \
//    { \
//        if constexpr (std::is_constructible_v<__type, Args...>) { \
//            return (new __type(args...))->GetMySharedPtr<__type>(); \
//        } \
//        return nullptr; \
//    } \
//private: \
//    static inline \
//        struct _ { \
//        _() { \
//            std::shared_ptr<StaticClassInfo> type = StaticClassInfo::RegisterType(GetHashCode_()); \
//            type->name = GetTypeName_(); \
//            type->Make = [](){return New_();}; \
//            type->file = __FILE__; \
//            type->isComponent = std::is_base_of_v<Component, __type> & !std::is_same_v<Component, __type>;



#define CLASSREGISTER1(__type) \
public: \
    const size_t GetHashCode() const override { return GetHashCode_(); } \
    const std::string GetTypeName() const override { return GetTypeName_(); } \
    std::shared_ptr<StaticClassInfo> GetStaticClassInfo() const override { return StaticClassInfo::GetInfo(GetHashCode_()); } \
    std::shared_ptr<Object> New() const override { return New_(); } \
    std::shared_ptr<Object> Copy() const override { \
        /*if constexpr (std::is_copy_constructible_v<__type>) { \
            return (new __type(*dynamic_cast<const __type*>(this)))->GetMySharedPtr<__type>(); \
        }*/ \
        return nullptr; \
    } \
    const static size_t GetHashCode_() { \
        const static size_t __hash__code__ = typeid(__type).hash_code(); \
        return __hash__code__; \
    } \
    const static std::string GetTypeName_() \
    { \
        const static std::string __class__name__ = \
            []() \
            { \
                std::string rawType = typeid(__type).name(); \
                std::stringstream ss(rawType); \
                std::string lastWord = "", word; \
                while (ss >> word) { \
                    lastWord = word; \
                } \
                return lastWord; \
            }(); \
        return __class__name__; \
    } \
    static std::shared_ptr<__type> New_() \
    { \
        if constexpr (std::is_constructible_v<__type>) { \
            return std::make_shared<__type>(); \
        } \
        return nullptr; \
    } \
    /*template<class ...Args> \
    static std::shared_ptr<__type> New_(Args... args) \
    { \
        if constexpr (std::is_constructible_v<__type, Args...>) { \
            return std::make_shared<__type>(args...); \
        } \
        return nullptr; \
    }*/ \
private: \
    static inline \
        struct _ { \
        _() { \
            std::shared_ptr<StaticClassInfo> type = StaticClassInfo::RegisterType(GetHashCode_()); \
            type->name = GetTypeName_(); \
            type->Make = [](){return New_();}; \
            type->file = __FILE__; \
            type->isComponent = std::is_base_of_v<Component, __type> & !std::is_same_v<Component, __type>;

#define CLASSREGISTER2() \
        } \
        ~_() { \
            StaticClassInfo::UnregisterType(GetHashCode_()); \
        } \
    } __init_class__;

#define DEFINEVAR(_type, _name) type->methods.emplace_back(#_name, [](Object* ptr){return ::Type::GetType(dynamic_cast<_type*>(ptr)->_name);});
#define DEFINEVARSETTER(_type, _name, _setter) type->methods.emplace_back(#_name, [](Object* ptr){return ::Type::GetType(dynamic_cast<_type*>(ptr)->_name).SetSetter(ptr->GetStaticClassInfo()->methods2[#_setter](ptr));});
#define DEFINESTATICVAR(_name) type->methods.emplace_back(#_name, [](Object* ptr){return ::Type::GetType(_name);});
#define DEFINEMETHOD(_type, _name) type->methods2[#_name] = [](Object* ptr){return ::Function::GetFunction(&_type::_name, dynamic_cast<_type*>(ptr)); };
#define ADDBASE(_name) type->AddBase<_name>();
#define PRIORITY(_val) type->priorityComponent = (size_t)_val;
#define PATHCOMPONENT(_val) type->pathToComponent = _val;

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


#define EMPTYCLASSREGISTER(_type) CLASSREGISTER1(_type) CLASSREGISTER2()