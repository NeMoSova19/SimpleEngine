#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <Engine/Components/Physics/Collider.hpp>
#include <Engine/MST/MST.hpp>

struct Ellipse : Collider, virtual Object
{
	Vector2 center{ Vector2::zero };
	Vector2 radius{ Vector2::zero };

	void Init(const Vector2& center, const Vector2& radius);
	void OnDraft(Draft&) override;

	Vector2 GetGlobalCenter() const;

	Vector2 GetPointFromAngle(float angle) const;

	float GetRadius(float angle) const;

	float GetSquaredRadius(float angle) const;

	AUTOCOMPLITEDCODE(Ellipse);
};

