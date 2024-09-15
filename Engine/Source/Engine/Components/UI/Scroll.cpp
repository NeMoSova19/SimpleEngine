#include <Engine/Components/UI/Scroll.hpp>


BasicClass* Scroll::New() { return new Scroll(); }      
BasicClass* Scroll::Copy() { return new Scroll(*this); }

std::string Scroll::GetName() { return "Scroll"; }
size_t Scroll::GetHash() { return typeid(Scroll).hash_code(); }

void Scroll::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		
		
		
		
		
		

        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> Scroll::GetFields()
{
    return 
	{

    };
}
SVariable Scroll::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{

    } [name] ();
}

std::vector<std::string> const& Scroll::GetFieldNames()
{ 
    static std::vector<std::string> v{ 

    };
    return v;
}

bool Scroll::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
  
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
  
    };
    Bridge::componentTable[typeid(Scroll).hash_code()].get = []() { return std::make_shared<Scroll>(); };
}
Scroll::_::~_() {
    Bridge::componentTable.erase(typeid(Scroll).hash_code());
}
