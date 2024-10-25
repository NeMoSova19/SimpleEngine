#pragma once
//#include <Engine/MST/SVariable.hpp>
//#include <Engine/MST/Iterator.hpp>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <nlohmann/json.hpp>

//using Json = nlohmann::json;

//struct Iter;
//struct Bridge;
//struct SVariable;
//struct BasicClass;
//
//struct BasicClass {
//
//    virtual BasicClass* New() = 0;
//    virtual BasicClass* Copy() = 0;
//
//    virtual std::string GetName() = 0;
//    virtual size_t      GetHash() = 0;
//    virtual void        Reset(std::string_view const& name = "") = 0;
//
//    virtual SVariable                                               GetField(std::string_view const& name) = 0;
//    virtual std::vector<std::pair<const std::string, SVariable>>    GetFields() = 0;
//    virtual bool                                                    HasFieldName(std::string_view const& name) = 0;
//    virtual std::vector<std::string> const&                         GetFieldNames() = 0;
//
//    virtual Json Serialize() = 0;
//    virtual void Deserialize(Json const& json) = 0;
//
//    BasicClass() = default;
//    virtual ~BasicClass() = default;
//};

#include <Engine/MST/Object.hpp>
#include <Engine/MST/Type.hpp>


#define AUTOCOMPLITEDCODE1(__type) \
public: \
    const size_t GetHashCode() const override { return GetHashCode_(); } \
    const std::string GetTypeName() const override { return GetTypeName_(); } \
    std::shared_ptr<Type> GetType() const override { return Type::GetType(GetHashCode_()); } \
    std::shared_ptr<Object> New() const override { return New_(); } \
    std::shared_ptr<Object> Copy() const override { \
        if constexpr (std::is_copy_constructible_v<__type>) { \
            return std::make_shared<__type>(*dynamic_cast<const __type*>(this)); \
        } \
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
    template<class ...Args> \
    static std::shared_ptr<__type> New_(Args... args) \
    { \
        if constexpr (std::is_constructible_v<__type, Args...>) { \
            return std::shared_ptr<__type>(new __type(args...)); \
        } \
        return nullptr; \
    } \
private: \
    static inline \
        struct _ { \
        _() { \
            auto type = Type::RegisterType(GetHashCode_()); \
            type->name = GetTypeName_();
#define AUTOCOMPLITEDCODE2(type) \
        } \
        ~_() { \
            Type::UnregisterType(GetHashCode_()); \
        } \
    } __init_class__;

#define AUTOCOMPLITEDCODEEX(__type, __code) AUTOCOMPLITEDCODE1(__type) \
__code \
AUTOCOMPLITEDCODE2(__type)

#define AUTOCOMPLITEDCODE(__type) AUTOCOMPLITEDCODE1(__type) \
AUTOCOMPLITEDCODE2(__type)