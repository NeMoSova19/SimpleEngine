#pragma once
#include <Engine/Core/Vector2.hpp>
#include <Engine/Components/Physics/Collider.hpp>

struct ENGINE_API Point : Collider
{
	void OnDraft(Draft&) override;

	Vector2 GetPosition() const;

	CLASSREGISTER1(Point)
		PATHFORCOMPONENT("Physics/")
	ADDBASES(Collider)
	CLASSREGISTER2
};