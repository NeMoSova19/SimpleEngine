#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/2D/Drawers.hpp>
#include <Engine/Components/UI/Toggle.hpp>
#include <Engine/Components/UI/UIText.hpp>

void Toggle::OnMousePressObject(MouseData) 
{
	if (_IsPressed) {
		if (toggleGroup && toggleGroup->GetAllowSwithOff() || !toggleGroup) {
			SetSelect(false);
		}
		return;
	}
	SetSelect(true);
}

void Toggle::OnMouseReleaseObject(MouseData) 
{
}

void Toggle::OnMouseEnterObject(MouseData) 
{
	if (GetGameObject()->HasComponent<Image>()) {
		if (_IsPressed) {
			GetGameObject()->GetComponent<Image>()->SetColor(SelectedColor * HoverColor);
		}
		else {
			GetGameObject()->GetComponent<Image>()->SetColor(DisabledColor * HoverColor);
		}
	}
}

void Toggle::OnMouseLeaveObject(MouseData) 
{
	if (GetGameObject()->HasComponent<Image>()) {
		if (_IsPressed) {
			GetGameObject()->GetComponent<Image>()->SetColor(SelectedColor);
		}
		else {
			GetGameObject()->GetComponent<Image>()->SetColor(DisabledColor);
		}
	}
}

void Toggle::Start()
{
	//CallOnMouseMove();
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
	

	//	if (GetGameObject()->HasComponent<Image>()) {
	//		if (GetGameObject()->transform->Contains(SuperMouse::MappedPos())) {
	//			if (_IsPressed) {
	//				GetGameObject()->GetComponent<Image>()->SetColor(SelectedColor * HoverColor);
	//			}
	//			else {
	//				GetGameObject()->GetComponent<Image>()->SetColor(DisabledColor * HoverColor);
	//			}
	//		}
	//		else {
	//			if (_IsPressed) {
	//				GetGameObject()->GetComponent<Image>()->SetColor(SelectedColor);
	//			}
	//			else {
	//				GetGameObject()->GetComponent<Image>()->SetColor(DisabledColor);
	//			}
	//		}
	//	}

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