#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <Engine/Components/Physics/Collider.hpp>

struct Point : Collider
{
	void OnDraft(Draft&) override;

	Vector2 GetPosition() const;

	CLASSREGISTER1(Point)
		ADDBASE(Collider)
		CLASSREGISTER2()
};