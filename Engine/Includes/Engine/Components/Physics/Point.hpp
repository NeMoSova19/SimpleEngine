#pragma once
#include <Engine/Core/Vector2.hpp>
#include <Engine/Components/Physics/Collider.hpp>

struct Point : Collider
{
	void OnDraft(Draft&) override;

	Vector2 GetPosition() const;

	CLASSREGISTER1(Point)
		PATHFORCOMPONENT("Physics/")
	ADDBASES(Point, Collider)
	CLASSREGISTER2(Point)
};