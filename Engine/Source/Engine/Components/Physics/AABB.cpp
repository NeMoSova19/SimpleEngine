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
	draft.SetColor(RGBA::Azure);
	draft.DrawRect(GetGameObject()->transform->GetGlobalPosition() + position + size / 2, size);
};
