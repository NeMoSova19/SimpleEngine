#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/UI/Mask.hpp>
#include <Engine/Window/Windower.hpp>

void Mask::SetPadding(float left, float top, float right, float bottom)
{
	left_p = left;
	top_p = top;
	right_p = right;
	bottom_p = bottom;
}

void Mask::Update()
{
	sf::FloatRect ir(*gameObject->transform);
	ir.left += left_p;
	ir.top += top_p;
	ir.width -= left_p + right_p;
	ir.height -= top_p + bottom_p;
	Windower::PushMask(ir);
}

void Mask::RUpdate()
{
	Windower::PopMask();
}

sf::FloatRect Mask::GetRect() const
{
	sf::FloatRect ir(*gameObject->transform);
	ir.left += left_p;
	ir.top += top_p;
	ir.width -= left_p + right_p;
	ir.height -= top_p + bottom_p;
	return ir;
}

sf::FloatRect Mask::Combine(sf::FloatRect fr1, sf::FloatRect fr2)
{
	float l1, r1, t1, d1;
	float l2, r2, t2, d2;

	l1 = fr1.left;
	r1 = l1 + fr1.width;
	t1 = fr1.top;
	d1 = t1 + fr1.height;

	l2 = fr2.left;
	r2 = l2 + fr2.width;
	t2 = fr2.top;
	d2 = t2 + fr2.height;

	auto [l_min, l_max] = std::minmax(l1, l2);
	auto [r_min, r_max] = std::minmax(r1, r2);
	auto [t_min, t_max] = std::minmax(t1, t2);
	auto [d_min, d_max] = std::minmax(d1, d2);

	if (r_max - l_min <= fr1.width + fr2.width) {
		if (d_max - t_min <= fr1.height + fr2.height) {
			return { l_max,t_max,r_min - l_max,d_min - t_max };
		}
	}
	return { 0,0,0,0 };
}


BasicClass* Mask::New() { return new Mask(); }      
BasicClass* Mask::Copy() { return new Mask(*this); }

std::string Mask::GetName() { return "Mask"; }
size_t Mask::GetHash() { return typeid(Mask).hash_code(); }

void Mask::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		IsActive = bool(true);
		gameObject = nullptr;
		left_p = float(0);
		top_p = float(0);
		right_p = float(0);
		bottom_p = float(0);

        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {
		{ "IsActive", [&]() { IsActive = bool(true); }},
		{ "gameObject", [&]() { gameObject = nullptr; }},
		{ "left_p", [&]() { left_p = float(0); }},
		{ "top_p", [&]() { top_p = float(0); }},
		{ "right_p", [&]() { right_p = float(0); }},
		{ "bottom_p", [&]() { bottom_p = float(0); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> Mask::GetFields()
{
    return 
	{
		{ "IsActive", SVariable(IsActive)},
		{ "gameObject", SVariable(gameObject)},
		{ "left_p", SVariable(left_p)},
		{ "top_p", SVariable(top_p)},
		{ "right_p", SVariable(right_p)},
		{ "bottom_p", SVariable(bottom_p)},

    };
}
SVariable Mask::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "IsActive", [&]() { return SVariable(IsActive); }},
		{ "gameObject", [&]() { return SVariable(gameObject); }},
		{ "left_p", [&]() { return SVariable(left_p); }},
		{ "top_p", [&]() { return SVariable(top_p); }},
		{ "right_p", [&]() { return SVariable(right_p); }},
		{ "bottom_p", [&]() { return SVariable(bottom_p); }},

    } [name] ();
}

std::vector<std::string> const& Mask::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"IsActive",
		"gameObject",
		"left_p",
		"top_p",
		"right_p",
		"bottom_p",

    };
    return v;
}

bool Mask::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "IsActive", 
		 "gameObject", 
		 "left_p", 
		 "top_p", 
		 "right_p", 
		 "bottom_p", 
  
    };
    return v.contains(name);
}



Json Mask::Serialize()
{
    return "";
}

void Mask::Deserialize(Json const& json)
{
}

Mask::_::_() {
    Bridge::componentTable[typeid(Mask).hash_code()].name = "Mask";
    Bridge::componentTable[typeid(Mask).hash_code()].variables = 
    {
		 "IsActive", 
		 "gameObject", 
		 "left_p", 
		 "top_p", 
		 "right_p", 
		 "bottom_p", 
  
    };
    Bridge::componentTable[typeid(Mask).hash_code()].get = []() { return std::make_shared<Mask>(); };
}
Mask::_::~_() {
    Bridge::componentTable.erase(typeid(Mask).hash_code());
}
