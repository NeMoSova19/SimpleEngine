#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/2D/Drawers.hpp>
#include <Engine/Components/UI/Toggle.hpp>
#include <Engine/Components/UI/Text.hpp>

void Toggle::OnMousePressObject(MouseButton key)
{
	if (_IsPressed) {
		if (toggleGroup && toggleGroup->GetAllowSwithOff() || !toggleGroup) {
			SetSelect(false);
		}
		return;
	}
	SetSelect(true);
}

void Toggle::OnMouseReleaseObject(MouseButton key)
{
}

void Toggle::OnMouseEnterObject()
{
	if (gameObject->HasComponent<Image>()) {
		if (_IsPressed) {
			gameObject->GetComponent<Image>()->SetColor(SelectedColor * HoverColor);
		}
		else {
			gameObject->GetComponent<Image>()->SetColor(DisabledColor * HoverColor);
		}
	}
}

void Toggle::OnMouseLeaveObject()
{
	if (gameObject->HasComponent<Image>()) {
		if (_IsPressed) {
			gameObject->GetComponent<Image>()->SetColor(SelectedColor);
		}
		else {
			gameObject->GetComponent<Image>()->SetColor(DisabledColor);
		}
	}
}

void Toggle::Start()
{
	CallOnMouseMove();
}

void Toggle::SetCallbackOnValueChanged(std::function<void(Toggle*)> f)
{
	FOnValueChanged.push_back(f);
}

void Toggle::SetSelectedColor(RGBA c)
{
	SelectedColor = c;
	//CallOnMouseMove();
	
}

void Toggle::SetDisabledColor(RGBA c)
{
	DisabledColor = c;
	//CallOnMouseMove();
}

void Toggle::SetSelect(bool b)
{
	if (_IsPressed == b) return;

	//for (auto u : FOnValueChanged) {
	//	u(this);
	//}

	_IsPressed = b;
	if (b) {
		if (toggleGroup) toggleGroup->TurnOn(this);
	}
	

	if (gameObject->HasComponent<Image>()) {
		if (gameObject->transform->Contains(SuperMouse::MappedPos())) {
			if (_IsPressed) {
				gameObject->GetComponent<Image>()->SetColor(SelectedColor * HoverColor);
			}
			else {
				gameObject->GetComponent<Image>()->SetColor(DisabledColor * HoverColor);
			}
		}
		else {
			if (_IsPressed) {
				gameObject->GetComponent<Image>()->SetColor(SelectedColor);
			}
			else {
				gameObject->GetComponent<Image>()->SetColor(DisabledColor);
			}
		}
	}

	//for (auto u : FOnValueChanged) { u(this); }
}

void Toggle::SetGroup(ToggleGroup* tg)
{
	if (toggleGroup) {
		toggleGroup->Del(this);
	}
	toggleGroup = tg;
	toggleGroup->Add(this);
}

RGBA Toggle::GetSelectedColor() const
{
	return SelectedColor;
}

RGBA Toggle::GetDisabledColor() const
{
	return DisabledColor;
}

bool Toggle::GetSelect() const
{
	return _IsPressed;
}

void Toggle::ResetGroup()
{
	if (toggleGroup) {
		toggleGroup->Del(this);
		toggleGroup = nullptr;
	}
}








void ToggleGroup::SetAllowSwithOff(bool b)
{
	allowSwithOff = b;
	if (!allowSwithOff) {
		bool b{ false };
		for (auto i : toggles) {
			b |= i->GetSelect();
		}
		if (!b) (*toggles.begin())->SetSelect(true);
	}
}

bool ToggleGroup::GetAllowSwithOff()
{
	return allowSwithOff;
}

void ToggleGroup::TurnOn(Toggle* t)
{
	for (auto i : toggles) {
		if (i != t)
			i->SetSelect(false);
	}
}

void ToggleGroup::Add(Toggle* t)
{
	toggles.insert(t);
	if (t->GetSelect()) {
		for (auto i : toggles) {
			if (i != t)
				i->SetSelect(false);
		}
		return;
	}
	if (!allowSwithOff) {
		bool b{ false };
		for (auto i : toggles) {
			b |= i->GetSelect();
		}
		if (!b) (*toggles.begin())->SetSelect(true);
	}
}

void ToggleGroup::Del(Toggle* t)
{
	toggles.erase(t);
}


BasicClass* Toggle::New() { return new Toggle(); }      
BasicClass* Toggle::Copy() { return new Toggle(*this); }

std::string Toggle::GetName() { return "Toggle"; }
size_t Toggle::GetHash() { return typeid(Toggle).hash_code(); }

void Toggle::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		IsActive = bool(true);
		gameObject = nullptr;
		users = std::vector<GameObject *>();
		now_user = size_t(0);
		selected_user = size_t(0);
		grabData = GrabData();
		HoverColor = RGBA(0, 0, 0, 40);
		TouchColor = RGBA(0, 0, 0, 80);
		NormalColor = RGBA(RGBA::White);
		_IsPressed = bool(false);
		FOnValueChanged = std::vector<std::function<void (Toggle *)>>();
		toggleGroup = nullptr;
		SelectedColor = RGBA(125, 255, 125);
		DisabledColor = RGBA(255, 125, 125);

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
		{ "HoverColor", [&]() { HoverColor = RGBA(0, 0, 0, 40); }},
		{ "TouchColor", [&]() { TouchColor = RGBA(0, 0, 0, 80); }},
		{ "NormalColor", [&]() { NormalColor = RGBA(RGBA::White); }},
		{ "_IsPressed", [&]() { _IsPressed = bool(false); }},
		{ "FOnValueChanged", [&]() { FOnValueChanged = std::vector<std::function<void (Toggle *)>>(); }},
		{ "toggleGroup", [&]() { toggleGroup = nullptr; }},
		{ "SelectedColor", [&]() { SelectedColor = RGBA(125, 255, 125); }},
		{ "DisabledColor", [&]() { DisabledColor = RGBA(255, 125, 125); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> Toggle::GetFields()
{
    return 
	{
		{ "IsActive", SVariable(IsActive)},
		{ "gameObject", SVariable(gameObject)},
		{ "users", SVariable(users)},
		{ "now_user", SVariable(now_user)},
		{ "selected_user", SVariable(selected_user)},
		{ "grabData", SVariable(grabData)},
		{ "HoverColor", SVariable(HoverColor)},
		{ "TouchColor", SVariable(TouchColor)},
		{ "NormalColor", SVariable(NormalColor)},
		{ "_IsPressed", SVariable(_IsPressed)},
		{ "FOnValueChanged", SVariable(FOnValueChanged)},
		{ "toggleGroup", SVariable(toggleGroup)},
		{ "SelectedColor", SVariable(SelectedColor)},
		{ "DisabledColor", SVariable(DisabledColor)},

    };
}
SVariable Toggle::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "IsActive", [&]() { return SVariable(IsActive); }},
		{ "gameObject", [&]() { return SVariable(gameObject); }},
		{ "users", [&]() { return SVariable(users); }},
		{ "now_user", [&]() { return SVariable(now_user); }},
		{ "selected_user", [&]() { return SVariable(selected_user); }},
		{ "grabData", [&]() { return SVariable(grabData); }},
		{ "HoverColor", [&]() { return SVariable(HoverColor); }},
		{ "TouchColor", [&]() { return SVariable(TouchColor); }},
		{ "NormalColor", [&]() { return SVariable(NormalColor); }},
		{ "_IsPressed", [&]() { return SVariable(_IsPressed); }},
		{ "FOnValueChanged", [&]() { return SVariable(FOnValueChanged); }},
		{ "toggleGroup", [&]() { return SVariable(toggleGroup); }},
		{ "SelectedColor", [&]() { return SVariable(SelectedColor); }},
		{ "DisabledColor", [&]() { return SVariable(DisabledColor); }},

    } [name] ();
}

std::vector<std::string> const& Toggle::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"IsActive",
		"gameObject",
		"users",
		"now_user",
		"selected_user",
		"grabData",
		"HoverColor",
		"TouchColor",
		"NormalColor",
		"_IsPressed",
		"FOnValueChanged",
		"toggleGroup",
		"SelectedColor",
		"DisabledColor",

    };
    return v;
}

bool Toggle::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "IsActive", 
		 "gameObject", 
		 "users", 
		 "now_user", 
		 "selected_user", 
		 "grabData", 
		 "HoverColor", 
		 "TouchColor", 
		 "NormalColor", 
		 "_IsPressed", 
		 "FOnValueChanged", 
		 "toggleGroup", 
		 "SelectedColor", 
		 "DisabledColor", 
  
    };
    return v.contains(name);
}



Json Toggle::Serialize()
{
    return "";
}

void Toggle::Deserialize(Json const& json)
{
}

Toggle::_::_() {
    Bridge::componentTable[typeid(Toggle).hash_code()].name = "Toggle";
    Bridge::componentTable[typeid(Toggle).hash_code()].variables = 
    {
		 "IsActive", 
		 "gameObject", 
		 "users", 
		 "now_user", 
		 "selected_user", 
		 "grabData", 
		 "HoverColor", 
		 "TouchColor", 
		 "NormalColor", 
		 "_IsPressed", 
		 "FOnValueChanged", 
		 "toggleGroup", 
		 "SelectedColor", 
		 "DisabledColor", 
  
    };
    Bridge::componentTable[typeid(Toggle).hash_code()].get = []() { return std::make_shared<Toggle>(); };
}
Toggle::_::~_() {
    Bridge::componentTable.erase(typeid(Toggle).hash_code());
}


BasicClass* ToggleGroup::New() { return new ToggleGroup(); }      
BasicClass* ToggleGroup::Copy() { return new ToggleGroup(*this); }

std::string ToggleGroup::GetName() { return "ToggleGroup"; }
size_t ToggleGroup::GetHash() { return typeid(ToggleGroup).hash_code(); }

void ToggleGroup::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		IsActive = bool(true);
		gameObject = nullptr;
		toggles = std::set<Toggle *>();
		allowSwithOff = bool(false);

        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {
		{ "IsActive", [&]() { IsActive = bool(true); }},
		{ "gameObject", [&]() { gameObject = nullptr; }},
		{ "toggles", [&]() { toggles = std::set<Toggle *>(); }},
		{ "allowSwithOff", [&]() { allowSwithOff = bool(false); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> ToggleGroup::GetFields()
{
    return 
	{
		{ "IsActive", SVariable(IsActive)},
		{ "gameObject", SVariable(gameObject)},
		{ "toggles", SVariable(toggles)},
		{ "allowSwithOff", SVariable(allowSwithOff)},

    };
}
SVariable ToggleGroup::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "IsActive", [&]() { return SVariable(IsActive); }},
		{ "gameObject", [&]() { return SVariable(gameObject); }},
		{ "toggles", [&]() { return SVariable(toggles); }},
		{ "allowSwithOff", [&]() { return SVariable(allowSwithOff); }},

    } [name] ();
}

std::vector<std::string> const& ToggleGroup::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"IsActive",
		"gameObject",
		"toggles",
		"allowSwithOff",

    };
    return v;
}

bool ToggleGroup::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "IsActive", 
		 "gameObject", 
		 "toggles", 
		 "allowSwithOff", 
  
    };
    return v.contains(name);
}



Json ToggleGroup::Serialize()
{
    return "";
}

void ToggleGroup::Deserialize(Json const& json)
{
}

ToggleGroup::_::_() {
    Bridge::componentTable[typeid(ToggleGroup).hash_code()].name = "ToggleGroup";
    Bridge::componentTable[typeid(ToggleGroup).hash_code()].variables = 
    {
		 "IsActive", 
		 "gameObject", 
		 "toggles", 
		 "allowSwithOff", 
  
    };
    Bridge::componentTable[typeid(ToggleGroup).hash_code()].get = []() { return std::make_shared<ToggleGroup>(); };
}
ToggleGroup::_::~_() {
    Bridge::componentTable.erase(typeid(ToggleGroup).hash_code());
}
