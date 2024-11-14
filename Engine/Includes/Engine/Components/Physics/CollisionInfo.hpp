#pragma once
#include <Engine/System/StandartTypes.hpp>

struct CollisionInfo {
	Vector2 pointA{ Vector2::invalid };
	Vector2 pointB{ Vector2::invalid };
	bool intersection{ false };

	CollisionInfo(const Vector2& a = Vector2::invalid, const Vector2& b = Vector2::invalid, const bool inters = false);

};