#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <Engine/Components/Physics/Collider.hpp>

struct Ellipse : Collider
{
	Vector2 center{ Vector2::zero };
	Vector2 radius{ Vector2::zero };

	void Init(const Vector2& center, const Vector2& radius);
	void OnDraft(Draft&) override;
	Vector2 pointFromAngle(float angle) const;

};

