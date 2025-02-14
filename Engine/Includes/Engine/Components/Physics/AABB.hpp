#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <Engine/Components/Physics/Collider.hpp>


struct AABB : Collider
{
	Vector2 size{ Vector2::zero };

	void Init(const Vector2& size);
	void OnDraft(Draft&) override;

	void OnCollisionStay(CollisionInfoForCollider const& ci) override;

	//void OnCollision(CollisionInfoForCollider const&) override;

	//void OnTrigger(CollisionInfoForTrigger const& ii) override {
	//	triggerState = ii.type == CollisionType::Stay;
	//}

	Vector2 GetTopLeft() const;

	Vector2 GetCenter() const;

	Vector2 GetBottomRight() const;

	CLASSREGISTER1(AABB)
		ADDBASE(Collider)
		DEFINEVAR(AABB, size)
		CLASSREGISTER2()
};

