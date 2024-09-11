#pragma once
#include <Engine/MST/BasicClass.hpp>
#include <functional>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <vector>
#include <memory>

struct Iter;
struct Bridge;
struct SVariable;
struct BasicClass;

#ifndef BRIDGE_DLL

#ifdef BRIDGE_EXPORTS
#define BRIDGE_DLL __declspec(dllexport)

#else								 
#define BRIDGE_DLL __declspec(dllimport)
#endif

#endif


struct ClassInfoBase {
    std::string name;
    std::vector<std::string> variables;
    std::function<std::shared_ptr<BasicClass> ()> get;
};

struct EnumInfoBase {
    std::string name;
    std::unordered_map<size_t, std::string> GetKeyValueMap;
    std::vector<std::pair<std::string, size_t>> GetValueKeyMap;
};

struct Bridge {
    BRIDGE_DLL static std::unordered_map<size_t, EnumInfoBase> enumTable;
    BRIDGE_DLL static std::unordered_map<size_t, ClassInfoBase> componentTable;
};

