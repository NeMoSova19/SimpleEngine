#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <Engine/Components/Physics/Collider.hpp>

struct Line : Collider
{
	Vector2 pointA{ Vector2::zero };
	Vector2 pointB{ Vector2::zero };
	bool infA{ false };
	bool infB{ false };

	void Init(const Vector2& pointa, const Vector2& pointb, const bool infa = false, const bool infb = false);
	void OnDraft(Draft&) override;

	Vector2 GetGlobalPointA() const;

	Vector2 GetGlobalPointB() const;

	Vector2 GetGlobalInfPointA() const;

	Vector2 GetGlobalInfPointB() const;

	Vector2 getVector() const;

	Vector2 getNormal() const;

};