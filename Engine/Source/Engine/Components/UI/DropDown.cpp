#include <Engine/Components/UI/LayoutGroup.hpp>
#include <Engine/Components/UI/DropDown.hpp>
#include <Engine/Components/2D/Drawers.hpp>
#include <Engine/Components/UI/Button.hpp>
#include <Engine/Components/UI/Text.hpp>

void DropDown::OnCreate()
{
	gameObject->transform->SetSize({ 120,h });

	gameObject->AddComponent<Image>()->SetColor(RGBA::Azure);
	auto cglg = gameObject->AddComponent<VerticalLayoutGroup>();
	cglg->SetSettings(VerticalLayoutGroup::ACAS);
	cglg->SetAlignment(Transform::Point::LU);
	cglg->SetAdaptiveHeight(true);

	main = &GameObject::Create();
	main->SetParent(gameObject);
	main->transform->SetLocalPosition({ 0,0 }, Transform::Point::LU, Transform::Point::LU);
	main->transform->SetWidth(gameObject->transform->GetWidth(), Transform::Point::LU);
	main->transform->SetHeight(h, Transform::Point::LU);
	main->transform->SetAnchor(0, 0, 1, 0);

	auto img = main->AddComponent<Image>();
	auto txt = main->AddComponent<Text>();
	auto btn = main->AddComponent<Button>();
	btn->SetCallbackOnPress(
		[this](Button*, MouseButton)
		{
			if (isOpen) {
				this->CollapseList();
			}
			else {
				this->ExpandList();
			}
			IEventOnEditable::CallOnEditable(gameObject, false, IEventOnEditable::State::Both);
		}
	);
	img->SetColor(RGBA::Amber);
	btn->SetNormalColor(RGBA::Amber);

	cglg->OnEditable(IEventOnEditable::State::Both);
}

void DropDown::Create(std::map<size_t, std::string> mss)
{
	
	Clear();
	for (auto u : mss) {
		lists[u.first] = __Create(u.first, std::wstring(u.second.begin(), u.second.end()));
	}
}
void DropDown::Create(std::map<size_t, std::wstring> mss)
{
	Clear();
	for (auto u : mss) {
		lists[u.first] = __Create(u.first, u.second);
	}
}

void DropDown::Create(std::vector<std::string> vs)
{
	Clear();
	size_t cnt{ 0 };
	for (auto u : vs) {
		lists[cnt] = __Create(cnt, std::wstring(u.begin(), u.end()));
		cnt++;
	}
}
void DropDown::Create(std::vector<std::wstring> vs) {
	Clear();
	size_t cnt{ 0 };
	for (auto u : vs) {
		lists[cnt] = __Create(cnt, u);
		cnt++;
	}
}

void DropDown::ExpandList()
{
	if (isOpen) return;
	isOpen = true;
	for (auto u : lists) {
		u.second->SetActive(true);
	}
}

void DropDown::CollapseList()
{
	if (!isOpen) return;
	isOpen = false;
	for (auto u : lists) {
		u.second->SetActive(false);
	}
}

void DropDown::Select(size_t n)
{
	if (selected == n && !isOpen) return;

	if (!lists.contains(n)) {
		if (lists.empty()) {
			selected = (size_t)-1;
			main->GetComponent<Text>()->SetText(L"Выберите");
			//for (auto u : FOnDeselect) {
			//	u(this, n);
			//}
			return;
		}
		else {
			n = (*lists.begin()).first;
		}
	}
	selected = n;
	main->GetComponent<Text>()->SetText(lists.at(n)->GetComponent<Text>()->GetText());
	//CollapseList();
	for (auto u : FOnSelect) {
		u(this, n);
	}
}

size_t DropDown::GetSelected()
{
	return selected;
}

void DropDown::Insert(size_t, std::wstring)
{
}

void DropDown::Clear(size_t)
{
}

void DropDown::Clear()
{
	for (auto u : lists) {
		u.second->Delete();
	}
	lists.clear();
}

void DropDown::SetCallbackOnSelect(std::function<void(DropDown*, size_t)> f)
{
	FOnSelect.push_back(f);
}

GameObject* DropDown::__Create(size_t n, std::wstring str)
{
	auto& l = GameObject::Create();
	l.SetParent(gameObject);
	l.transform->SetSize({ gameObject->transform->GetWidth(), h });
	l.transform->SetAnchor(0, 0, 1, 0);
	auto img = l.AddComponent<Image>();
	img->SetColor(RGBA::Cyan);
	auto txt = l.AddComponent<Text>();
	txt->SetText(str);
	auto btn = l.AddComponent<Button>();
	btn->SetNormalColor(RGBA::Cyan);
	btn->SetCallbackOnPress(
		[this, n](Button*, MouseButton)
		{
			this->Select(n);
			this->CollapseList();
		}
	);
	l.SetActive(false);
	return &l;
}

void DropDown::OnMousePressOutObject(MouseButton)
{
	//CollapseList();
}


BasicClass* DropDown::New() { return new DropDown(); }      
BasicClass* DropDown::Copy() { return new DropDown(*this); }

std::string DropDown::GetName() { return "DropDown"; }
size_t DropDown::GetHash() { return typeid(DropDown).hash_code(); }

void DropDown::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		IsActive = bool(true);
		gameObject = nullptr;
		users = std::vector<GameObject *>();
		now_user = size_t(0);
		selected_user = size_t(0);
		grabData = GrabData();
		main = nullptr;
		list = nullptr;
		selected = size_t((size_t)-1);
		h = float(30);
		isOpen = bool(false);
		lists = std::map<size_t, GameObject *>();
		FOnSelect = std::vector<std::function<void (DropDown *, size_t)>>();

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
		{ "main", [&]() { main = nullptr; }},
		{ "list", [&]() { list = nullptr; }},
		{ "selected", [&]() { selected = size_t((size_t)-1); }},
		{ "h", [&]() { h = float(30); }},
		{ "isOpen", [&]() { isOpen = bool(false); }},
		{ "lists", [&]() { lists = std::map<size_t, GameObject *>(); }},
		{ "FOnSelect", [&]() { FOnSelect = std::vector<std::function<void (DropDown *, size_t)>>(); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> DropDown::GetFields()
{
    return 
	{
		{ "IsActive", SVariable(IsActive)},
		{ "gameObject", SVariable(gameObject)},
		{ "users", SVariable(users)},
		{ "now_user", SVariable(now_user)},
		{ "selected_user", SVariable(selected_user)},
		{ "grabData", SVariable(grabData)},
		{ "main", SVariable(main)},
		{ "list", SVariable(list)},
		{ "selected", SVariable(selected)},
		{ "h", SVariable(h)},
		{ "isOpen", SVariable(isOpen)},
		{ "lists", SVariable(lists)},
		{ "FOnSelect", SVariable(FOnSelect)},

    };
}
SVariable DropDown::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "IsActive", [&]() { return SVariable(IsActive); }},
		{ "gameObject", [&]() { return SVariable(gameObject); }},
		{ "users", [&]() { return SVariable(users); }},
		{ "now_user", [&]() { return SVariable(now_user); }},
		{ "selected_user", [&]() { return SVariable(selected_user); }},
		{ "grabData", [&]() { return SVariable(grabData); }},
		{ "main", [&]() { return SVariable(main); }},
		{ "list", [&]() { return SVariable(list); }},
		{ "selected", [&]() { return SVariable(selected); }},
		{ "h", [&]() { return SVariable(h); }},
		{ "isOpen", [&]() { return SVariable(isOpen); }},
		{ "lists", [&]() { return SVariable(lists); }},
		{ "FOnSelect", [&]() { return SVariable(FOnSelect); }},

    } [name] ();
}

std::vector<std::string> const& DropDown::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"IsActive",
		"gameObject",
		"users",
		"now_user",
		"selected_user",
		"grabData",
		"main",
		"list",
		"selected",
		"h",
		"isOpen",
		"lists",
		"FOnSelect",

    };
    return v;
}

bool DropDown::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "IsActive", 
		 "gameObject", 
		 "users", 
		 "now_user", 
		 "selected_user", 
		 "grabData", 
		 "main", 
		 "list", 
		 "selected", 
		 "h", 
		 "isOpen", 
		 "lists", 
		 "FOnSelect", 
  
    };
    return v.contains(name);
}



Json DropDown::Serialize()
{
    return "";
}

void DropDown::Deserialize(Json const& json)
{
}

DropDown::_::_() {
    Bridge::componentTable[typeid(DropDown).hash_code()].name = "DropDown";
    Bridge::componentTable[typeid(DropDown).hash_code()].variables = 
    {
		 "IsActive", 
		 "gameObject", 
		 "users", 
		 "now_user", 
		 "selected_user", 
		 "grabData", 
		 "main", 
		 "list", 
		 "selected", 
		 "h", 
		 "isOpen", 
		 "lists", 
		 "FOnSelect", 
  
    };
    Bridge::componentTable[typeid(DropDown).hash_code()].get = []() { return std::make_shared<DropDown>(); };
}
DropDown::_::~_() {
    Bridge::componentTable.erase(typeid(DropDown).hash_code());
}
