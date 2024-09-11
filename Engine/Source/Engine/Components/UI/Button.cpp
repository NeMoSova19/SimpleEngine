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


int Button::ini()
{
	return 0;
};