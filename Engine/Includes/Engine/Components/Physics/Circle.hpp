#pragma once
#include <Engine/Core/Vector2.hpp>
#include <Engine/Components/Physics/Collider.hpp>


struct Circle : Collider
{
	float radius{ 100 };
	
	void Init(const float& radius);
	void OnDraft(Draft&) override;

	//void OnTrigger(CollisionInfoForTrigger const& ii) override {
	//	triggerState = ii.type == CollisionType::Stay;
	//}

	Vector2 GetCenter() const;

	float GetRadius() const;

	float GetSquaredRadius() const;

	CLASSREGISTER1(Circle)
		PATHFORCOMPONENT("Physics/")
	ADDBASES(Circle, Collider)
	DEFINEVAR(Circle, radius)
	CLASSREGISTER2(Circle)
};