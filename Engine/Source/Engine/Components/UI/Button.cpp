#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/2D/Drawers.hpp>
#include <Engine/Components/UI/Button.hpp>
#include <Engine/Components/UI/Text.hpp>

void Button::Start()
{
	if (gameObject->HasComponent<Text>()) {
		gameObject->GetComponent<Text>()->SetText(L"Button");
	}
	CallOnMouseMove();
}

void Button::OnEditable(IEventOnEditable::State)
{
	CallOnMouseMove();
}

void Button::SetCallbackOnPress(std::function<void(Button*, MouseButton)> f)
{
	FOnMousePress.push_back(f);
}

void Button::SetCallbackOnRelease(std::function<void(Button*, MouseButton)> f)
{
	FOnMouseRelease.push_back(f);
}

void Button::SetCallbackOnEnter(std::function<void(Button*)> f)
{
	FOnMouseEnter.push_back(f);
}

void Button::SetCallbackOnExit(std::function<void(Button*)> f)
{
	FOnMouseExit.push_back(f);
}

void Button::SetNormalColor(RGBA c)
{
	NormalColor = c;
}
void Button::SetHoverColor(RGBA c)
{
	HoverColor = c;
}
void Button::SetTouchColor(RGBA c)
{
	TouchColor = c;
}

RGBA Button::GetNormalColor() const
{
	return NormalColor;
}

RGBA Button::GetHoverColor() const
{
	return HoverColor;
}

RGBA Button::GetTouchColor() const
{
	return TouchColor;
}

void Button::OnMousePressObject(MouseButton mb)
{
	_IsPressed = true;
	if (gameObject->HasComponent<Image>())
		gameObject->GetComponent<Image>()->SetColor(NormalColor*TouchColor);

	for (auto u : FOnMousePress) {
			u(this, mb);
	}
}

void Button::OnMouseReleaseObject(MouseButton mb)
{
	_IsPressed = false;
	if (gameObject->HasComponent<Image>())
		gameObject->GetComponent<Image>()->SetColor(NormalColor * HoverColor);

	for (auto u : FOnMouseRelease) {
		u(this, mb);
	}
}

void Button::OnMouseEnterObject()
{
	if (gameObject->HasComponent<Image>())
		gameObject->GetComponent<Image>()->SetColor(NormalColor * HoverColor);

	for (auto u : FOnMouseEnter) {
		u(this);
	}
}
void Button::OnMouseLeaveObject()
{
	if (gameObject->HasComponent<Image>())
		gameObject->GetComponent<Image>()->SetColor(NormalColor);

	for (auto u : FOnMouseExit) {
		u(this);
	}
}


BasicClass* Button::New() { return new Button(); }      
BasicClass* Button::Copy() { return new Button(*this); }

std::string Button::GetName() { return "Button"; }
size_t Button::GetHash() { return typeid(Button).hash_code(); }

void Button::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		IsActive = bool(true);
		gameObject = nullptr;
		users = std::vector<GameObject *>();
		now_user = size_t(0);
		selected_user = size_t(0);
		grabData = GrabData();
		FOnMousePress = std::vector<std::function<void (Button *, MouseButton)>>();
		FOnMouseRelease = std::vector<std::function<void (Button *, MouseButton)>>();
		FOnMouseEnter = std::vector<std::function<void (Button *)>>();
		FOnMouseExit = std::vector<std::function<void (Button *)>>();
		HoverColor = RGBA(0, 0, 0, 40);
		TouchColor = RGBA(0, 0, 0, 80);
		NormalColor = RGBA(RGBA::White);
		_IsPressed = bool(false);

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
		{ "FOnMousePress", [&]() { FOnMousePress = std::vector<std::function<void (Button *, MouseButton)>>(); }},
		{ "FOnMouseRelease", [&]() { FOnMouseRelease = std::vector<std::function<void (Button *, MouseButton)>>(); }},
		{ "FOnMouseEnter", [&]() { FOnMouseEnter = std::vector<std::function<void (Button *)>>(); }},
		{ "FOnMouseExit", [&]() { FOnMouseExit = std::vector<std::function<void (Button *)>>(); }},
		{ "HoverColor", [&]() { HoverColor = RGBA(0, 0, 0, 40); }},
		{ "TouchColor", [&]() { TouchColor = RGBA(0, 0, 0, 80); }},
		{ "NormalColor", [&]() { NormalColor = RGBA(RGBA::White); }},
		{ "_IsPressed", [&]() { _IsPressed = bool(false); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> Button::GetFields()
{
    return 
	{
		{ "IsActive", SVariable(IsActive)},
		{ "gameObject", SVariable(gameObject)},
		{ "users", SVariable(users)},
		{ "now_user", SVariable(now_user)},
		{ "selected_user", SVariable(selected_user)},
		{ "grabData", SVariable(grabData)},
		{ "FOnMousePress", SVariable(FOnMousePress)},
		{ "FOnMouseRelease", SVariable(FOnMouseRelease)},
		{ "FOnMouseEnter", SVariable(FOnMouseEnter)},
		{ "FOnMouseExit", SVariable(FOnMouseExit)},
		{ "HoverColor", SVariable(HoverColor)},
		{ "TouchColor", SVariable(TouchColor)},
		{ "NormalColor", SVariable(NormalColor)},
		{ "_IsPressed", SVariable(_IsPressed)},

    };
}
SVariable Button::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "IsActive", [&]() { return SVariable(IsActive); }},
		{ "gameObject", [&]() { return SVariable(gameObject); }},
		{ "users", [&]() { return SVariable(users); }},
		{ "now_user", [&]() { return SVariable(now_user); }},
		{ "selected_user", [&]() { return SVariable(selected_user); }},
		{ "grabData", [&]() { return SVariable(grabData); }},
		{ "FOnMousePress", [&]() { return SVariable(FOnMousePress); }},
		{ "FOnMouseRelease", [&]() { return SVariable(FOnMouseRelease); }},
		{ "FOnMouseEnter", [&]() { return SVariable(FOnMouseEnter); }},
		{ "FOnMouseExit", [&]() { return SVariable(FOnMouseExit); }},
		{ "HoverColor", [&]() { return SVariable(HoverColor); }},
		{ "TouchColor", [&]() { return SVariable(TouchColor); }},
		{ "NormalColor", [&]() { return SVariable(NormalColor); }},
		{ "_IsPressed", [&]() { return SVariable(_IsPressed); }},

    } [name] ();
}

std::vector<std::string> const& Button::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"IsActive",
		"gameObject",
		"users",
		"now_user",
		"selected_user",
		"grabData",
		"FOnMousePress",
		"FOnMouseRelease",
		"FOnMouseEnter",
		"FOnMouseExit",
		"HoverColor",
		"TouchColor",
		"NormalColor",
		"_IsPressed",

    };
    return v;
}

bool Button::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "IsActive", 
		 "gameObject", 
		 "users", 
		 "now_user", 
		 "selected_user", 
		 "grabData", 
		 "FOnMousePress", 
		 "FOnMouseRelease", 
		 "FOnMouseEnter", 
		 "FOnMouseExit", 
		 "HoverColor", 
		 "TouchColor", 
		 "NormalColor", 
		 "_IsPressed", 
  
    };
    return v.contains(name);
}



Json Button::Serialize()
{
    return "";
}

void Button::Deserialize(Json const& json)
{
}

Button::_::_() {
    Bridge::componentTable[typeid(Button).hash_code()].name = "Button";
    Bridge::componentTable[typeid(Button).hash_code()].variables = 
    {
		 "IsActive", 
		 "gameObject", 
		 "users", 
		 "now_user", 
		 "selected_user", 
		 "grabData", 
		 "FOnMousePress", 
		 "FOnMouseRelease", 
		 "FOnMouseEnter", 
		 "FOnMouseExit", 
		 "HoverColor", 
		 "TouchColor", 
		 "NormalColor", 
		 "_IsPressed", 
  
    };
    Bridge::componentTable[typeid(Button).hash_code()].get = []() { return std::make_shared<Button>(); };
}
Button::_::~_() {
    Bridge::componentTable.erase(typeid(Button).hash_code());
}
