#pragma once
#include <Engine/Core/Vector2.hpp>
#include <Engine/Components/Physics/Collider.hpp>

struct Line : Collider
{
	Vector2 pointA{ Vector2::zero };
	Vector2 pointB{ Vector2::zero };
	bool infA{ false };
	bool infB{ false };

	void Init(const Vector2& pointa, const Vector2& pointb, const bool infa = false, const bool infb = false);
	void OnDraft(Draft&) override;

	void FixedUpdate() override;

	Vector2 GetPointA() const;

	Vector2 GetPointB() const;

	Vector2 GetInfPointA() const;

	Vector2 GetInfPointB() const;

	Vector2 getVector() const;

	Vector2 getNormal() const;

	float GetFuncX(float y);
	float GetFuncY(float x);

	CLASSREGISTER1(Line)
		PATHFORCOMPONENT("Physics/")
	ADDBASES(Line, Collider)
	DEFINEVAR(Line, pointA)
	DEFINEVAR(Line, pointB)
	DEFINEVAR(Line, infA)
	DEFINEVAR(Line, infB)
	CLASSREGISTER2(Line)
};