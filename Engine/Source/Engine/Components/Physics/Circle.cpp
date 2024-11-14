#include <Engine/Components/Physics/Circle.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/GameObject.hpp>

void Circle::Init(const Vector2& center, const float& radius)
{
	this->center = center;
	this->radius = radius;
}

void Circle::OnDraft(Draft& draft) {
	draft.SetColor(RGBA::Green);
	draft.DrawCircle(GetGameObject()->transform->GetGlobalPosition() + center, radius);
};

Vector2 Circle::GetGlobalCenter() const {
	return GetGameObject()->transform->GetGlobalPosition() + center;
}

float Circle::GetRadius() const {
	return radius;
}

float Circle::GetSquaredRadius() const {
	return radius * radius;
}
