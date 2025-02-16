#include <Engine/Components/UI/LayoutGroup.hpp>
#include <Engine/Components/UI/DropDown.hpp>
#include <Engine/Components/2D/Drawers.hpp>
#include <Engine/Components/UI/Button.hpp>
#include <Engine/Components/UI/UIText.hpp>

void DropDown::Awake()
{
	GetGameObject()->transform->SetSize({ 120,h });

	GetGameObject()->AddComponent<Image>()->SetColor(RGBA::Azure);
	auto cglg = GetGameObject()->AddComponent<VerticalLayoutGroup>();
	cglg->SetSettings(VerticalLayoutGroup::ACAS);
	cglg->SetAlignment(Transform::Point::LU);
	cglg->SetAdaptiveHeight(true);

	main = GameObject::Create();
	main->SetParent(gameObject);
	main->transform->SetLocalPosition({ 0,0 }, Transform::Point::LU, Transform::Point::LU);
	main->transform->SetWidth(GetGameObject()->transform->GetWidth(), Transform::Point::LU);
	main->transform->SetHeight(h, Transform::Point::LU);
	main->transform->SetAnchor(0, 0, 1, 0);

	auto img = main->AddComponent<Image>();
	auto txt = main->AddComponent<TextComponent>();
	auto btn = main->AddComponent<Button>();
	btn->SetCallbackOnPress(
		[this](Button*, MouseData)
		{
			if (isOpen) {
				this->CollapseList();
			}
			else {
				this->ExpandList();
			}
			//IEventOnEditable::CallOnEditable(gameObject.lock(), false, IEventOnEditable::State::Both);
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
	for (auto& u : vs) {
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
			main->GetComponent<TextComponent>()->SetText(L"Select"); //Выберите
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
	main->GetComponent<TextComponent>()->SetText(lists.at(n)->GetComponent<TextComponent>()->GetText());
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

std::shared_ptr<GameObject> DropDown::__Create(size_t n, std::wstring str)
{
	auto l = GameObject::Create();
	l->SetParent(gameObject);
	l->transform->SetSize({ GetGameObject()->transform->GetWidth(), h });
	l->transform->SetAnchor(0, 0, 1, 0);
	auto img = l->AddComponent<Image>();
	img->SetColor(RGBA::Cyan);
	auto txt = l->AddComponent<TextComponent>();
	txt->SetText(str);
	auto btn = l->AddComponent<Button>();
	btn->SetNormalColor(RGBA::Cyan);
	btn->SetCallbackOnPress(
		[this, n](Button*, MouseData)
		{
			this->Select(n);
			this->CollapseList();
		}
	);
	l->SetActive(false);
	return l;
}

void DropDown::OnMousePressOutObject(MouseData)
{
	//CollapseList();
}