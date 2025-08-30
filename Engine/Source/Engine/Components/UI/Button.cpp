#include <Engine/Core/ITransform.hpp>
#include <Engine/Components/2D/Image.hpp>
#include <Engine/Components/UI/Button.hpp>
#include <Engine/Core/GameObject.hpp>
//#include <Engine/Components/UI/UIText.hpp>

void Button::Start()
{
	//if (GetGameObject()->HasComponent<TextComponent>()) {
		//GetGameObject()->GetComponent<TextComponent>()->SetText(L"Button");
	//}
}

void Button::OnEditable(EditData)
{
}

void Button::SetCallbackOnPress(std::function<void(Button*, MouseData)> f)
{
	FOnMousePress.push_back(f);
}

void Button::SetCallbackOnRelease(std::function<void(Button*, MouseData)> f)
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

void Button::OnMousePressObject(MouseData data) 
{
	_IsPressed = true;
	if (GetGameObject()->HasComponent<Image>())
		GetGameObject()->GetComponent<Image>()->SetColor(NormalColor*TouchColor);

	for (auto u : FOnMousePress) {
		u(this, data);
	}
}

void Button::OnMouseReleaseObject(MouseData data)
{
	_IsPressed = false;
	if (GetGameObject()->HasComponent<Image>())
		GetGameObject()->GetComponent<Image>()->SetColor(NormalColor * HoverColor);

	for (auto u : FOnMouseRelease) {
		u(this, data);
	}
}

void Button::OnMouseEnterObject(MouseData data)
{
	if (GetGameObject()->HasComponent<Image>())
		GetGameObject()->GetComponent<Image>()->SetColor(NormalColor * HoverColor);

	for (auto u : FOnMouseEnter) {
		u(this);
	}
}

void Button::OnMouseLeaveObject(MouseData data)
{
	if (GetGameObject()->HasComponent<Image>())
		GetGameObject()->GetComponent<Image>()->SetColor(NormalColor);

	for (auto u : FOnMouseExit) {
		u(this);
	}
}