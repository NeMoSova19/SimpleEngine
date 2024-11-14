#include <Engine/Components/Physics/AABB.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/GameObject.hpp>

void AABB::Init(const Vector2& pos, const Vector2& size)
{
	position = pos;
	this->size = size;
	end = pos + size;
}

void AABB::OnDraft(Draft& draft) {
	draft.SetColor(RGBA::Yellow);
	draft.DrawRectFrame(GetGameObject()->transform->GetGlobalPosition() + position + size / 2, size);
	Collider::OnDraft(draft);
}

Vector2 AABB::GetGlobalPosition() const {
	return GetGameObject()->transform->GetGlobalPosition() + position;
}

Vector2 AABB::GetGlobalCenter() const {
	return GetGlobalPosition() + size * 0.5f;
}

Vector2 AABB::GetGlobalEnd() const {
	return GetGameObject()->transform->GetGlobalPosition() + end;
}
