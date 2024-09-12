#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/2D/Drawers.hpp>
#include <Engine/Components/UI/Slider.hpp>


void Slider::OnCreate()
{
	fill = &GameObject::Create();
	cursor = &GameObject::Create();

	gameObject->AddComponent<Image>();
	fill->AddComponent<Image>();
	cursor->AddComponent<Image>();

	gameObject->GetComponent<Image>()->SetColor(RGBA::White);
	fill->GetComponent<Image>()->SetColor(RGBA::White);
	cursor->GetComponent<Image>()->SetColor(RGBA::Green);

	gameObject->GetComponent<Image>()->SetImage("Textures/line_light.png");
	fill->GetComponent<Image>()->SetImage("Textures/line2_light.png");
	cursor->GetComponent<Image>()->SetImage("Textures/circle3_light.png");

	fill->SetParent(gameObject);
	cursor->SetParent(gameObject);

	fill->transform->SetSize({ __Standart_cursor_width / 2, gameObject->transform->GetHeight()});
	cursor->transform->SetSize({ __Standart_cursor_width, gameObject->transform->GetHeight() });

	float ix = fill->GetComponent<Image>()->GetImageSize().x * (fill->transform->GetWidth() / gameObject->transform->GetWidth());
	fill->GetComponent<Image>()->SetImageRect({ 0,0 }, { ix, fill->GetComponent<Image>()->GetImageSize().y });

	fill->transform->SetLocalPosition({ 0, 0 }, Transform::Point::LC, Transform::Point::LC);
	cursor->transform->SetLocalPosition({ 0, 0 }, Transform::Point::LC, Transform::Point::LC);
}

void Slider::OnMousePressObject(MouseButton)
{
	if (gameObject->transform->Contains(SuperMouse::MappedPos())) {
		clicked = true;
		upd1();
	}

}

void Slider::OnMouseRelease(MouseButton)
{
	clicked = false;
}

void Slider::OnMouseMove()
{
	if (clicked) {
		upd1();
	}
}

void Slider::OnEditable(IEventOnEditable::State)
{

	float cursor_width = gameObject->transform->GetHeight();
	cursor->transform->SetSize({ cursor_width, cursor_width });
	cursor->transform->SetGlobalX(gameObject->transform->GetGlobalX(Transform::Point::LU) + value * (gameObject->transform->GetWidth() - cursor_width), Transform::Point::LU);
	
	fill->transform->SetSize(gameObject->transform->GetSize());
	fill->transform->SetLocalPosition({ 0,0 });
	fill->transform->SetWidth(value * (gameObject->transform->GetWidth() - cursor_width) + cursor_width / 2, Transform::Point::LU);

	float ix = fill->GetComponent<Image>()->GetImageSize().x * (fill->transform->GetWidth() / gameObject->transform->GetWidth());
	fill->GetComponent<Image>()->SetImageRect({ 0,0 }, { ix, fill->GetComponent<Image>()->GetImageSize().y });
}

void Slider::upd1()
{
	float x = SuperMouse::MappedPos().x;
	float cursor_width = cursor->transform->GetWidth();
	float saved_value = value;

	if (x - cursor_width / 2 < gameObject->transform->GetGlobalX(Transform::Point::LC)) {
		value = 0;
	}
	else if (x + cursor_width / 2 > gameObject->transform->GetGlobalX(Transform::Point::RC)) {
		value = 1;
	}
	else {
		x -= gameObject->transform->GetGlobalX(Transform::Point::LC);
		value = (x - cursor_width / 2) / (gameObject->transform->GetWidth() - cursor_width);
	}
	if (whole) value = (std::round(value * (to - from) + from) - from) / (to - from);
	
	if (value == saved_value) return;

	for (auto u : FOnValueChanged) { u(this); }
	cursor->transform->SetGlobalX(gameObject->transform->GetGlobalX(Transform::Point::LU) + value * (gameObject->transform->GetWidth() - cursor_width), Transform::Point::LU);
	fill->transform->SetWidth(value * (gameObject->transform->GetWidth() - cursor_width) + cursor_width / 2, Transform::Point::LU);

	float ix = fill->GetComponent<Image>()->GetImageSize().x * (fill->transform->GetWidth()/gameObject->transform->GetWidth());
	fill->GetComponent<Image>()->SetImageRect({ 0,0 }, { ix, fill->GetComponent<Image>()->GetImageSize().y});
}

void Slider::upd2()
{
	float cursor_width = cursor->transform->GetWidth();
	float saved_value = value;

	if (whole) value = (std::round(value * (to - from) + from) - from) / (to - from);
	
	//if (value == saved_value) return;

	for (auto u : FOnValueChanged) { u(this); }
	cursor->transform->SetGlobalX(gameObject->transform->GetGlobalX(Transform::Point::LU) + value * (gameObject->transform->GetWidth() - cursor_width), Transform::Point::LU);
	fill->transform->SetWidth(value * (gameObject->transform->GetWidth() - cursor_width) + cursor_width / 2, Transform::Point::LU);

	float ix = fill->GetComponent<Image>()->GetImageSize().x * (fill->transform->GetWidth() / gameObject->transform->GetWidth());
	fill->GetComponent<Image>()->SetImageRect({ 0,0 }, { ix, fill->GetComponent<Image>()->GetImageSize().y });
}

void Slider::SetValueAbs(float _value)
{
	if (_value < 0) _value = 0;
	if (_value > 1) _value = 1;
	value = _value;
	upd2();
}

void Slider::SetValue(float _value)
{
	if (_value < from) _value = 0;
	if (_value > to) _value = 1;
	value = (_value - from) / (to - from);
	upd2();
}

void Slider::SetMinValue(float _min)
{
	if (_min > to) _min = to;
	from = _min;
	upd2();
}

void Slider::SetMaxValue(float _max)
{
	if (_max < from) _max = from;
	to = _max;
	upd2();
}

void Slider::SetWholeValue(bool _b)
{
	whole = _b;
	upd2();
}

float Slider::GetValueAbs()
{
	return value;
}

float Slider::GetValue()
{
	return from + value*(to-from);
}

float Slider::GetMinValue()
{
	return from;
}

float Slider::GetMaxValue()
{
	return to;
}

bool Slider::GetWholeValue()
{
	return whole;
}

void Slider::SetCallbackOnValueChanged(std::function<void(Slider*)> f)
{
	FOnValueChanged.push_back(f);
}


BasicClass* Slider::New() { return new Slider(); }      
BasicClass* Slider::Copy() { return new Slider(*this); }

std::string Slider::GetName() { return "Slider"; }
size_t Slider::GetHash() { return typeid(Slider).hash_code(); }

void Slider::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		IsActive = bool(true);
		gameObject = nullptr;
		users = std::vector<GameObject *>();
		now_user = size_t(0);
		selected_user = size_t(0);
		grabData = GrabData();
		cursor = nullptr;
		fill = nullptr;
		clicked = bool(false);
		value = float(0);
		whole = bool(false);
		from = float(0);
		to = float(1);
		__Standart_cursor_width = float(20);
		FOnValueChanged = std::vector<std::function<void (Slider *)>>();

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
		{ "cursor", [&]() { cursor = nullptr; }},
		{ "fill", [&]() { fill = nullptr; }},
		{ "clicked", [&]() { clicked = bool(false); }},
		{ "value", [&]() { value = float(0); }},
		{ "whole", [&]() { whole = bool(false); }},
		{ "from", [&]() { from = float(0); }},
		{ "to", [&]() { to = float(1); }},
		{ "__Standart_cursor_width", [&]() { __Standart_cursor_width = float(20); }},
		{ "FOnValueChanged", [&]() { FOnValueChanged = std::vector<std::function<void (Slider *)>>(); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> Slider::GetFields()
{
    return 
	{
		{ "IsActive", SVariable(IsActive)},
		{ "gameObject", SVariable(gameObject)},
		{ "users", SVariable(users)},
		{ "now_user", SVariable(now_user)},
		{ "selected_user", SVariable(selected_user)},
		{ "grabData", SVariable(grabData)},
		{ "cursor", SVariable(cursor)},
		{ "fill", SVariable(fill)},
		{ "clicked", SVariable(clicked)},
		{ "value", SVariable(value)},
		{ "whole", SVariable(whole)},
		{ "from", SVariable(from)},
		{ "to", SVariable(to)},
		{ "__Standart_cursor_width", SVariable(__Standart_cursor_width)},
		{ "FOnValueChanged", SVariable(FOnValueChanged)},

    };
}
SVariable Slider::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "IsActive", [&]() { return SVariable(IsActive); }},
		{ "gameObject", [&]() { return SVariable(gameObject); }},
		{ "users", [&]() { return SVariable(users); }},
		{ "now_user", [&]() { return SVariable(now_user); }},
		{ "selected_user", [&]() { return SVariable(selected_user); }},
		{ "grabData", [&]() { return SVariable(grabData); }},
		{ "cursor", [&]() { return SVariable(cursor); }},
		{ "fill", [&]() { return SVariable(fill); }},
		{ "clicked", [&]() { return SVariable(clicked); }},
		{ "value", [&]() { return SVariable(value); }},
		{ "whole", [&]() { return SVariable(whole); }},
		{ "from", [&]() { return SVariable(from); }},
		{ "to", [&]() { return SVariable(to); }},
		{ "__Standart_cursor_width", [&]() { return SVariable(__Standart_cursor_width); }},
		{ "FOnValueChanged", [&]() { return SVariable(FOnValueChanged); }},

    } [name] ();
}

std::vector<std::string> const& Slider::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"IsActive",
		"gameObject",
		"users",
		"now_user",
		"selected_user",
		"grabData",
		"cursor",
		"fill",
		"clicked",
		"value",
		"whole",
		"from",
		"to",
		"__Standart_cursor_width",
		"FOnValueChanged",

    };
    return v;
}

bool Slider::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "IsActive", 
		 "gameObject", 
		 "users", 
		 "now_user", 
		 "selected_user", 
		 "grabData", 
		 "cursor", 
		 "fill", 
		 "clicked", 
		 "value", 
		 "whole", 
		 "from", 
		 "to", 
		 "__Standart_cursor_width", 
		 "FOnValueChanged", 
  
    };
    return v.contains(name);
}



Json Slider::Serialize()
{
    return "";
}

void Slider::Deserialize(Json const& json)
{
}

Slider::_::_() {
    Bridge::componentTable[typeid(Slider).hash_code()].name = "Slider";
    Bridge::componentTable[typeid(Slider).hash_code()].variables = 
    {
		 "IsActive", 
		 "gameObject", 
		 "users", 
		 "now_user", 
		 "selected_user", 
		 "grabData", 
		 "cursor", 
		 "fill", 
		 "clicked", 
		 "value", 
		 "whole", 
		 "from", 
		 "to", 
		 "__Standart_cursor_width", 
		 "FOnValueChanged", 
  
    };
    Bridge::componentTable[typeid(Slider).hash_code()].get = []() { return std::make_shared<Slider>(); };
}
Slider::_::~_() {
    Bridge::componentTable.erase(typeid(Slider).hash_code());
}
