#pragma once
#include <Engine/Core/Vector2.hpp>
#include <Engine/Components/Physics/Collider.hpp>

struct Capsule : Collider
{
	Vector2 size{ Vector2::zero };

	void Init(const Vector2& size);
	void OnDraft(Draft&) override;

	//void OnTrigger(CollisionInfoForTrigger const& ii) override {
	//	triggerState = ii.type == CollisionType::Stay;
	//}

	Vector2 GetTopLeft() const;

	Vector2 GetBottomRight() const;

	Vector2 GetCenter() const;

	float GetRadius() const;

	Vector2 GetCircleACenter() const;

	Vector2 GetCircleBCenter() const;

	Vector2 GetAABBTopLeft() const;

	Vector2 GetAABBBottomRight() const;

	CLASSREGISTER1(Capsule)
		PATHFORCOMPONENT("Physics/")
	ADDBASES(Capsule, Collider)
	DEFINEVAR(Capsule, size)
	CLASSREGISTER2(Capsule)
};