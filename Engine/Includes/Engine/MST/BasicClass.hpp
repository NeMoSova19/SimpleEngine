#pragma once
//#include <Engine/MST/SVariable.hpp>
//#include <Engine/MST/Iterator.hpp>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <nlohmann/json.hpp>

using Json = nlohmann::json;

//struct Iter;
//struct Bridge;
struct SVariable;
//struct BasicClass;

struct BasicClass {

    virtual BasicClass* New() = 0;
    virtual BasicClass* Copy() = 0;

    virtual std::string GetName() = 0;
    virtual size_t      GetHash() = 0;
    virtual void        Reset(std::string_view const& name = "") = 0;

    virtual SVariable                                               GetField(std::string_view const& name) = 0;
    virtual std::vector<std::pair<const std::string, SVariable>>    GetFields() = 0;
    virtual bool                                                    HasFieldName(std::string_view const& name) = 0;
    virtual std::vector<std::string> const&                         GetFieldNames() = 0;

    virtual Json Serialize() = 0;
    virtual void Deserialize(Json const& json) = 0;

    BasicClass() = default;
    virtual ~BasicClass() = default;
};