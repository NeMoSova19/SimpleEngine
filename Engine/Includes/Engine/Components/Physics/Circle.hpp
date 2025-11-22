#pragma once
#include <Engine/Core/Vector2.hpp>
#include <Engine/Components/Physics/Collider.hpp>


struct ENGINE_API Circle : Collider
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
	ADDBASES(Collider)
	DEFINEVAR(radius)
	CLASSREGISTER2
};