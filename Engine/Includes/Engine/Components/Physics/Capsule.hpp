#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <Engine/Components/Physics/Collider.hpp>

struct Capsule : Collider, virtual Object
{
	Vector2 position{ Vector2::zero };
	Vector2 size{ Vector2::zero };

	void Init(const Vector2& pos, const Vector2& size);
	void OnDraft(Draft&) override;

	Vector2 GetGlobalPosition() const;

	Vector2 GetGlobalEnd() const;

	Vector2 GetGlobalCenter() const;

	float GetRadius() const;

	Vector2 GetCircleAGlobalCenter() const;

	Vector2 GetCircleBGlobalCenter() const;

	EMPTYCLASSREGISTER(Capsule);
};