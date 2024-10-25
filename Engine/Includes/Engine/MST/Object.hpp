#pragma once
#include <string>
#include <memory>

struct Type;

struct Object
{
    Object() = default;
    virtual ~Object() = default;

    //static bool EqualTypes(const std::shared_ptr<Object> objA, const std::shared_ptr<Object> objB);
    //virtual bool EqualTypes(const std::shared_ptr<Object> obj) const;

    virtual const size_t GetHashCode() const = 0;
    virtual const std::string GetTypeName() const = 0;
    // Вернет nullptr в случае невозможности создания объекта
    virtual std::shared_ptr<Object> New() const = 0;
    // Вернет nullptr в случае невозможности копирования объекта
    virtual std::shared_ptr<Object> Copy() const = 0;
    virtual std::shared_ptr<Type> GetType() const = 0;
};

template<class T>
struct Base : virtual Object
{
    const size_t GetHashCode() const override {
        return GetHashCode_();
    }

    const std::string GetTypeName() const override
    {
        return GetTypeName_();
    }

    std::shared_ptr<Type> GetType() const override {
        return Type::GetType(GetHashCode_());
    }

    // Вернет nullptr в случае невозможности создания объекта
    std::shared_ptr<Object> New() const override
    {
        return New_();
    }

    // Вернет nullptr в случае невозможности копирования объекта
    std::shared_ptr<Object> Copy() const override
    {
        if constexpr (std::is_copy_constructible_v<T>) {
            return std::make_shared<T>(*dynamic_cast<const T*>(this));
        }
        return nullptr;
    }

    const static size_t GetHashCode_() {
        const static size_t __hash__code__ = typeid(T).hash_code();
        return __hash__code__;
    }

    const static std::string GetTypeName_()
    {
        const static std::string __class__name__ =
            []()
            {
                std::string rawType = typeid(T).name();
                std::stringstream ss(rawType);
                std::string lastWord = "", word;
                while (ss >> word) {
                    lastWord = word;
                }
                return lastWord;
            }();
        return __class__name__;
    }

    // Вернет nullptr в случае невозможности создания объекта
    static std::shared_ptr<T> New_()
    {
        if constexpr (std::is_constructible_v<T>) {
            return std::make_shared<T>();
        }
        return nullptr;
    }

    // Вернет nullptr в случае невозможности создания объекта
    template<class ...Args>
    static std::shared_ptr<T> New_(Args... args)
    {
        if constexpr (std::is_constructible_v<T, Args...>) {
            return std::shared_ptr<T>(new T(args...));
        }
        return nullptr;
    }

private:
    static inline
        struct _ {
        _() {
            auto type = Type::RegisterType(GetHashCode_());
            type->name = GetTypeName_();
        }
        ~_() {
            Type::UnregisterType(GetHashCode_());
        }
    } __init_class__;
};

#include <Engine/MST/Type.hpp>