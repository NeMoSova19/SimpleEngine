#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <Engine/Components/Physics/Collider.hpp>
#include <Engine/MST/MST.hpp>

struct Circle : Collider, virtual Object
{
	Vector2 center{ Vector2::zero };
	float radius{ 0 };
	
	void Init(const Vector2& center, const float& radius);
	void OnDraft(Draft&) override;

	Vector2 GetGlobalCenter() const;

	float GetRadius() const;

	float GetSquaredRadius() const;

	AUTOCOMPLITEDCODE(Circle);
};

