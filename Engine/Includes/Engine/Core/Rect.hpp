#pragma once
#include <Engine/Serialization/Serialization.hpp>
#include <Engine/Core/Vector2.hpp>

struct Rect
{
	Rect() = default;
	Rect(float left, float top, float right, float bottom) : left(left), top(top), right(right), bottom(bottom) {}
	Rect(Vector2 left_top, Vector2 right_bottom) : left(left_top.x), top(left_top.y), right(right_bottom.x), bottom(right_bottom.y) {}
	Vector2 LeftTop() const { return { left, top }; }
	Vector2 RightBottom() const { return { right, bottom }; }
	Vector2 Plus() const { return { right + left, bottom + top }; }
	Vector2 Minus() const { return { right - left, bottom - top }; }
	bool IsZero() const { return !(left || top || right || bottom); }
	float left{ 0 }, top{ 0 }, right{ 0 }, bottom{ 0 };

	CLASSREGISTER1(Rect)
	DEFINEVAR(left)
	DEFINEVAR(top)
	DEFINEVAR(right)
	DEFINEVAR(bottom)
	CLASSREGISTER2
};