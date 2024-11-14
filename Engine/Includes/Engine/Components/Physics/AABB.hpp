#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <Engine/Components/Physics/Collider.hpp>
#include <Engine/MST/MST.hpp>

struct AABB : Collider, virtual Object
{
	Vector2 position{ Vector2::zero };
	Vector2 size{ Vector2::zero };
	Vector2 end{ Vector2::zero };

	void Init(const Vector2& pos, const Vector2& size);
	void OnDraft(Draft&) override;

	Vector2 GetGlobalPosition() const;

	Vector2 GetGlobalCenter() const;

	Vector2 GetGlobalEnd() const;

	AUTOCOMPLITEDCODE(AABB);
};

