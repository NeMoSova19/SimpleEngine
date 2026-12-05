#pragma once
#include <list>
#include <string>
#include <filesystem>
#include <unordered_map>

#ifndef BRIDGE_DLL

#ifdef BRIDGE_EXPORTS
#define BRIDGE_DLL __declspec(dllexport)

#else								 
#define BRIDGE_DLL __declspec(dllimport)
#endif

#endif

struct Type;
struct Function;
struct Component;
namespace fs = std::filesystem;

struct BRIDGE_DLL StaticEnumInfo
{
    static StaticEnumInfo& RegisterNewEnum(size_t hash_code) {
        return membersRegistry[hash_code];
    }

    static void UnregisterEnum(size_t hash_code) {
        membersRegistry.erase(hash_code);
    }

    static StaticEnumInfo& GetEnum(size_t hash_code) {
        return membersRegistry[hash_code];
    }

    template<class T>
    static StaticEnumInfo& GetEnum() {
        return membersRegistry[typeid(T).hash_code()];
    }

    void RegisterPair(std::string key, size_t val) {
        original_keys.push_back(key);
        data_key_value[key] = val;
        data_value_key[val] = key;
    }

    std::string name{ "none" };
    std::unordered_map<std::string, size_t> data_key_value;
    std::unordered_map<size_t, std::string> data_value_key;
    std::list<std::string> original_keys;

    StaticEnumInfo() = default;
    StaticEnumInfo(StaticEnumInfo&&) = default;
    static std::unordered_map<size_t, StaticEnumInfo> membersRegistry;
private:
    StaticEnumInfo(StaticEnumInfo const&) = default;
};