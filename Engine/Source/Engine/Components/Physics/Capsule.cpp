#include <Engine/Components/Physics/Capsule.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/GameObject.hpp>


void Capsule::Init(const Vector2& size)
{
	this->size = size;
}

void Capsule::OnDraft(Draft& draft) {
	if (triggerState)
		draft.SetColor(RGBA::Red);
	else
		draft.SetColor(RGBA::Amber);

	draft.DrawCapsuleFrame(GetCenter(), size);
}

Vector2 Capsule::GetTopLeft() const {
	return GetGameObject()->transform->GetGlobalPosition() - size / 2;
}

Vector2 Capsule::GetBottomRight() const {
	return GetGameObject()->transform->GetGlobalPosition() + size / 2;
}

Vector2 Capsule::GetCenter() const {
	return GetGameObject()->transform->GetGlobalPosition();
	//return GetTopLeft() + size * 0.5f;
}

float Capsule::GetRadius() const {
	if (size.x > size.y) return size.y / 2.f;
	return size.x / 2.f;
}

Vector2 Capsule::GetCircleACenter() const {
	const Vector2 globalPos = GetTopLeft();
	if (size.x > size.y) {
		return { globalPos.x + size.y / 2.f, globalPos.y + size.y / 2.f };
	}
	return { globalPos.x + size.x / 2.f, globalPos.y + size.x / 2.f };
}

Vector2 Capsule::GetCircleBCenter() const {
	const Vector2 globalPos = GetTopLeft();
	if (size.x > size.y) {
		return { globalPos.x + size.x - size.y / 2.f, globalPos.y + size.y / 2.f };
	}
	return { globalPos.x + size.x / 2.f, globalPos.y + size.y - size.x / 2.f };
}

Vector2 Capsule::GetAABBTopLeft() const
{
	if (size.x > size.y) 
		return GetGameObject()->transform->GetGlobalPosition() - size / 2 + Vector2(size.y / 2, 0);
	return GetGameObject()->transform->GetGlobalPosition() - size / 2 + Vector2(0, size.x / 2);
}

Vector2 Capsule::GetAABBBottomRight() const
{
	if (size.x > size.y)
		return GetGameObject()->transform->GetGlobalPosition() + size / 2 - Vector2(size.y / 2, 0);
	return GetGameObject()->transform->GetGlobalPosition() + size / 2 - Vector2(0, size.x / 2);
}

