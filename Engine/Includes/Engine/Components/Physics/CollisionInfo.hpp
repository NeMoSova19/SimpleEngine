#pragma once
#include <Engine/System/StandartTypes.hpp>

struct GameObject;

enum class CollisionType {
	None,
	Enter,
	Stay,
	Exit
};

struct CollisionInfo {
	Vector2 pointA{ Vector2::invalid };
	Vector2 pointB{ Vector2::invalid };
	bool intersection{ false };

	CollisionType type{ CollisionType::None };

	CollisionInfo(const Vector2& a = Vector2::invalid, const Vector2& b = Vector2::invalid, const bool inters = false);

};

struct IntersectionInfo {
	CollisionType type{ CollisionType::None };

	std::shared_ptr<GameObject> with;

	IntersectionInfo(const CollisionType _type, std::shared_ptr<GameObject> _with) : type(_type), with(_with) {}
};