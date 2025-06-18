#pragma once
#include <Engine/Core/Vector2.hpp>
#include <Engine/Components/Physics/Collider.hpp>
#include <Engine/Events/Delegate.hpp>


struct AABB : Collider
{
	Vector2 size{ Vector2::zero };

	void Init(const Vector2& size);
	void OnDraft(Draft&) override;

	void OnCollisionStay(CollisionInfoForCollider const& ci) override;

	Vector2 GetTopLeft() const;

	Vector2 GetCenter() const;

	Vector2 GetBottomRight() const;

	CLASSREGISTER1(AABB)
	PATHFORCOMPONENT("Physics/")
	ADDBASES(AABB, Collider)
	DEFINEVAR(AABB, size)
	CLASSREGISTER2(AABB)
};

