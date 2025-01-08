#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <Engine/Components/Physics/Collider.hpp>

struct Capsule : Collider, virtual Object
{
	Vector2 size{ Vector2::zero };

	void Init(const Vector2& size);
	void OnDraft(Draft&) override;

	void OnTrigger(IntersectionInfo const&) override;

	Vector2 GetTopLeft() const;

	Vector2 GetBottomRight() const;

	Vector2 GetCenter() const;

	float GetRadius() const;

	Vector2 GetCircleACenter() const;

	Vector2 GetCircleBCenter() const;

	EMPTYCLASSREGISTER(Capsule);
};