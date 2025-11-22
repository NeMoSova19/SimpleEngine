#pragma once
#include <Engine/Core/Vector2.hpp>

struct GameObject;
struct Collider;

enum class CollisionType {
	None,
	Enter,
	Stay,
	Exit
};

struct ENGINE_API CollisionInfoForTrigger {
	CollisionInfoForTrigger() = default;
	CollisionInfoForTrigger(std::shared_ptr<Collider> thisCollider, std::shared_ptr<Collider> otherCollider) 
		: thisCollider(thisCollider), otherCollider(otherCollider) 
	{}

	std::shared_ptr<Collider> thisCollider{ nullptr }; // collider that collided
	std::shared_ptr<Collider> otherCollider{ nullptr }; // the collider with which the collision occurred
};

struct ENGINE_API CollisionInfoForCollider : CollisionInfoForTrigger {
	CollisionInfoForCollider() = default;
	Vector2 normal; // collision normal, default = {0,0}
	float depth{ 0 }; // penetration depth, default = 0

	std::vector<Vector2> contactPoints; // временно
};

//struct CollisionInfo {
//	// нормаль от центров каждого коллайдера умноженная на глубину проникновения
//	Vector2 directionA{ Vector2::invalid }; 
//	Vector2 directionB{ Vector2::invalid };
//
//	std::vector<Vector2> contactPoints;
//
//	Vector2 pointA{ Vector2::invalid };
//	Vector2 pointB{ Vector2::invalid };
//	bool intersection{ false };
//
//	CollisionType type{ CollisionType::None };
//
//	CollisionInfo(const Vector2& a = Vector2::invalid, const Vector2& b = Vector2::invalid, const bool inters = false);
//};

//struct IntersectionInfo {
//	CollisionType type{ CollisionType::None };
//
//	std::shared_ptr<GameObject> with;
//
//	IntersectionInfo(const CollisionType _type, std::shared_ptr<GameObject> _with) : type(_type), with(_with) {}
//};