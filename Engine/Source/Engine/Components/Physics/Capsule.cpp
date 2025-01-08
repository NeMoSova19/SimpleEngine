#include <Engine/Components/Physics/Capsule.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/GameObject.hpp>

void Capsule::Init(const Vector2& pos, const Vector2& size)
{
	position = pos;
	this->size = size;
}

void Capsule::OnDraft(Draft& draft) {
	draft.SetColor(RGBA::Amber);
	draft.DrawCapsule(GetGlobalCenter(), size / 2.f);
	//const Vector2 globalPos = GetGlobalPosition();
	//if (size.x > size.y) {
	//	draft.DrawRectFrame(globalPos + size / 2.f, { size.x - size.y, size.y });
	//	draft.DrawCircle({ globalPos.x + size.y / 2.f, globalPos.y + size.y / 2.f }, size.y / 2.f);
	//	draft.DrawCircle({ globalPos.x + size.x - size.y / 2.f, globalPos.y + size.y / 2.f }, size.y / 2.f);
	//}
	//else {
	//	draft.DrawRectFrame(globalPos + size / 2, { size.x, size.y - size.x});
	//	draft.DrawCircle({ globalPos.x + size.x / 2.f, globalPos.y + size.x / 2.f }, size.x / 2.f);
	//	draft.DrawCircle({ globalPos.x + size.x / 2.f, globalPos.y + size.y - size.x / 2.f }, size.x / 2.f);
	//}
}

Vector2 Capsule::GetGlobalPosition() const {
	return GetGameObject()->transform->GetGlobalPosition() + position;
}

Vector2 Capsule::GetGlobalEnd() const {
	return GetGameObject()->transform->GetGlobalPosition() + position + size;
}

Vector2 Capsule::GetGlobalCenter() const {
	return GetGlobalPosition() + size * 0.5f;
}

float Capsule::GetRadius() const {
	if (size.x > size.y) return size.y / 2.f;
	return size.x / 2.f;
}

Vector2 Capsule::GetCircleAGlobalCenter() const {
	const Vector2 globalPos = GetGlobalPosition();
	if (size.x > size.y) {
		return { globalPos.x + size.y / 2.f, globalPos.y + size.y / 2.f };
	}
	return { globalPos.x + size.x / 2.f, globalPos.y + size.x / 2.f };
}

Vector2 Capsule::GetCircleBGlobalCenter() const {
	const Vector2 globalPos = GetGlobalPosition();
	if (size.x > size.y) {
		return { globalPos.x + size.x - size.y / 2.f, globalPos.y + size.y / 2.f };
	}
	return { globalPos.x + size.x / 2.f, globalPos.y + size.y - size.x / 2.f };
}

