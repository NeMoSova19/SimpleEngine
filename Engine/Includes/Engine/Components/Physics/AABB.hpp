#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <Engine/Components/Physics/Collider.hpp>


struct AABB : Collider, virtual Object
{
	Vector2 size{ Vector2::zero };

	void Init(const Vector2& size);
	void OnDraft(Draft&) override;

	void OnTrigger(IntersectionInfo const&) override;

	Vector2 GetTopLeft() const;

	Vector2 GetCenter() const;

	Vector2 GetBottomRight() const;

	EMPTYCLASSREGISTER(AABB);
};

