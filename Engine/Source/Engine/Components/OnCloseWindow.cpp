#include <Engine/Components/OnCloseWindow.hpp>


BasicClass* Main::New() { return new Main(); }      
BasicClass* Main::Copy() { return new Main(*this); }

std::string Main::GetName() { return "Main"; }
size_t Main::GetHash() { return typeid(Main).hash_code(); }

void Main::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		IsActive = bool(true);
		gameObject = nullptr;

        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {
		{ "IsActive", [&]() { IsActive = bool(true); }},
		{ "gameObject", [&]() { gameObject = nullptr; }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> Main::GetFields()
{
    return 
	{
		{ "IsActive", SVariable(IsActive)},
		{ "gameObject", SVariable(gameObject)},

    };
}
SVariable Main::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "IsActive", [&]() { return SVariable(IsActive); }},
		{ "gameObject", [&]() { return SVariable(gameObject); }},

    } [name] ();
}

std::vector<std::string> const& Main::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"IsActive",
		"gameObject",

    };
    return v;
}

bool Main::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "IsActive", 
		 "gameObject", 
  
    };
    return v.contains(name);
}



Json Main::Serialize()
{
    return "";
}

void Main::Deserialize(Json const& json)
{
}

Main::_::_() {
    Bridge::componentTable[typeid(Main).hash_code()].name = "Main";
    Bridge::componentTable[typeid(Main).hash_code()].variables = 
    {
		 "IsActive", 
		 "gameObject", 
  
    };
    Bridge::componentTable[typeid(Main).hash_code()].get = []() { return std::make_shared<Main>(); };
}
Main::_::~_() {
    Bridge::componentTable.erase(typeid(Main).hash_code());
}
