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
