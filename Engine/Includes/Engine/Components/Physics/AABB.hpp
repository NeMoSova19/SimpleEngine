#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <Engine/Components/Physics/Collider.hpp>

struct AABB : Collider
{
	Vector2 position{ Vector2::zero };
	Vector2 size{ Vector2::zero };
	Vector2 end{ Vector2::zero };

	void Init(const Vector2& pos, const Vector2& size);
	void OnDraft(Draft&) override;

};

