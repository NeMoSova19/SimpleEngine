#pragma once
#include <Engine/Serialization/Serialization.hpp>
#include <Engine/Core/Vector2.hpp>
#include <Engine/Core/Vector3.hpp>

struct ENGINE_API Cube
{
	Cube() = default;

	Cube(float left, float top, float right, float bottom, float front, float back) 
		: left(left), top(top), right(right), bottom(bottom), front(front), back(back) {}

	Cube(Vector2 left_top, Vector2 right_bottom, Vector2 front_back) 
		: left(left_top.x), top(left_top.y), right(right_bottom.x), bottom(right_bottom.y), front(front_back.x), back(front_back.y) {}

	Cube(Vector3 min_volume, Vector3 max_volume) 
		: left(min_volume.x), top(min_volume.y), right(max_volume.x), bottom(max_volume.y), front(max_volume.z), back(min_volume.z) {}

	Vector3 LeftTopBack() const { return { left, top, back }; }
	Vector3 RightBottomFront() const { return { right, bottom, front }; }
	Vector3 Plus() const { return { right + left, bottom + top, front + back }; }
	Vector3 Minus() const { return { right - left, bottom - top, front - back }; }

	bool IsZero() const { return !(left || top || right || bottom || front || back); }
	float left{ 0 }, top{ 0 }, right{ 0 }, bottom{ 0 }, front{ 0 }, back{ 0 };

	CLASSREGISTER1(Cube)
		DEFINEVAR(left)
		DEFINEVAR(top)
		DEFINEVAR(right)
		DEFINEVAR(bottom)
		DEFINEVAR(front)
		DEFINEVAR(back)
		CLASSREGISTER2
};