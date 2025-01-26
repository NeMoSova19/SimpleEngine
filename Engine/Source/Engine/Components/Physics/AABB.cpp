#include <Engine/Components/Physics/AABB.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/GameObject.hpp>

void AABB::Init(const Vector2& size)
{
	this->size = size;
}

void AABB::OnDraft(Draft& draft) {
	if(triggerState)
		draft.SetColor(RGBA::Red);
	else
		draft.SetColor(RGBA::Yellow);

	draft.DrawRectFrame(GetTopLeft() + size / 2.f, size);
	
	// Временное решение WIP
	Collider::OnDraft(draft);
}

void AABB::OnCollisionStay(CollisionInfoForCollider const& ci)
{
	GetGameObject()->transform->Move(ci.normal * ci.depth);
}

//void AABB::OnCollision(CollisionInfo const& ci)
//{
//}


Vector2 AABB::GetTopLeft() const {
	return GetGameObject()->transform->GetGlobalPosition() - size / 2;
}

Vector2 AABB::GetCenter() const {
	return GetGameObject()->transform->GetGlobalPosition();
}

Vector2 AABB::GetBottomRight() const {
	return GetGameObject()->transform->GetGlobalPosition() + size / 2;
}
