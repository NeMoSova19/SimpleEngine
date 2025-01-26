#include <Engine/Components/Physics/Circle.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/GameObject.hpp>

void Circle::Init(const float& radius)
{
	this->radius = radius;
}

void Circle::OnDraft(Draft& draft) {
	if (triggerState)
		draft.SetColor(RGBA::Red);
	else
		draft.SetColor(RGBA::Green);
	
	draft.DrawCircleFrame(GetCenter(), radius);
};

Vector2 Circle::GetCenter() const {
	return GetGameObject()->transform->GetGlobalPosition();
}

float Circle::GetRadius() const {
	return radius;
}

float Circle::GetSquaredRadius() const {
	return radius * radius;
}
