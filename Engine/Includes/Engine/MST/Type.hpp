#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>

struct Object;

struct Type {
public:
    template<class T>
    friend struct Base;

    template<class T>
    static std::shared_ptr<Type> GetType() { return GetType(typeid(T).hash_code()); }
    static std::shared_ptr<Type> GetType(const size_t typeId);
    static std::shared_ptr<Type> GetType(std::shared_ptr<Object> obj);

    std::string   name{ "-None" };
    std::string   file{ "-None" };
    size_t        line{ 0 };

    std::vector<std::shared_ptr<Type>>  bases;
    std::vector<std::shared_ptr<Type>>  children;

    static std::shared_ptr<Type> RegisterType(const size_t typeId);
    static void UnregisterType(const size_t typeId);
private:
    Type() = default;


    static inline std::unordered_map<size_t, std::shared_ptr<Type>> typeRegistry;
};

#include <Engine/MST/Object.hpp>