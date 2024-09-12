#include <Engine/Components/UI/Scroll.hpp>


BasicClass* Scroll::New() { return new Scroll(); }      
BasicClass* Scroll::Copy() { return new Scroll(*this); }

std::string Scroll::GetName() { return "Scroll"; }
size_t Scroll::GetHash() { return typeid(Scroll).hash_code(); }

void Scroll::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		IsActive = bool(true);
		gameObject = nullptr;
		users = std::vector<GameObject *>();
		now_user = size_t(0);
		selected_user = size_t(0);
		grabData = GrabData();

        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {
		{ "IsActive", [&]() { IsActive = bool(true); }},
		{ "gameObject", [&]() { gameObject = nullptr; }},
		{ "users", [&]() { users = std::vector<GameObject *>(); }},
		{ "now_user", [&]() { now_user = size_t(0); }},
		{ "selected_user", [&]() { selected_user = size_t(0); }},
		{ "grabData", [&]() { grabData = GrabData(); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> Scroll::GetFields()
{
    return 
	{
		{ "IsActive", SVariable(IsActive)},
		{ "gameObject", SVariable(gameObject)},
		{ "users", SVariable(users)},
		{ "now_user", SVariable(now_user)},
		{ "selected_user", SVariable(selected_user)},
		{ "grabData", SVariable(grabData)},

    };
}
SVariable Scroll::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "IsActive", [&]() { return SVariable(IsActive); }},
		{ "gameObject", [&]() { return SVariable(gameObject); }},
		{ "users", [&]() { return SVariable(users); }},
		{ "now_user", [&]() { return SVariable(now_user); }},
		{ "selected_user", [&]() { return SVariable(selected_user); }},
		{ "grabData", [&]() { return SVariable(grabData); }},

    } [name] ();
}

std::vector<std::string> const& Scroll::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"IsActive",
		"gameObject",
		"users",
		"now_user",
		"selected_user",
		"grabData",

    };
    return v;
}

bool Scroll::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "IsActive", 
		 "gameObject", 
		 "users", 
		 "now_user", 
		 "selected_user", 
		 "grabData", 
  
    };
    return v.contains(name);
}



Json Scroll::Serialize()
{
    return "";
}

void Scroll::Deserialize(Json const& json)
{
}

Scroll::_::_() {
    Bridge::componentTable[typeid(Scroll).hash_code()].name = "Scroll";
    Bridge::componentTable[typeid(Scroll).hash_code()].variables = 
    {
		 "IsActive", 
		 "gameObject", 
		 "users", 
		 "now_user", 
		 "selected_user", 
		 "grabData", 
  
    };
    Bridge::componentTable[typeid(Scroll).hash_code()].get = []() { return std::make_shared<Scroll>(); };
}
Scroll::_::~_() {
    Bridge::componentTable.erase(typeid(Scroll).hash_code());
}
