#pragma once
#include <Engine/Components/Physics/Collider.hpp>
#include <Engine/Components/Physics/CollisionInfo.hpp>

void IsIntersection(size_t hash1, std::shared_ptr<Collider> coll1, size_t hash2, std::shared_ptr<Collider> coll2);

void FindCollision(size_t hash1, std::shared_ptr<Collider> coll1, size_t hash2, std::shared_ptr<Collider> coll2);


