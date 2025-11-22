#pragma once
#include <Engine/Serialization/Serialization.hpp>
#include <Engine/Core/Vector2.hpp>

struct ENGINE_API Rect
{
	Rect() = default;
	Rect(float left, float top, float right, float bottom);
	Rect(Vector2 left_top, Vector2 right_bottom);
	Vector2 LeftTop() const;
	Vector2 RightBottom() const;
	Vector2 Plus() const;
	Vector2 Minus() const;
	bool IsZero() const;
	bool Contains(Vector2 const& point) const;

	float left{ 0 }, top{ 0 }, right{ 0 }, bottom{ 0 };

	CLASSREGISTER1(Rect)
	DEFINEVAR(left)
	DEFINEVAR(top)
	DEFINEVAR(right)
	DEFINEVAR(bottom)
	CLASSREGISTER2
};