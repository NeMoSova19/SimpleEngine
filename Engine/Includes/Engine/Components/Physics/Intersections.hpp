#pragma once
#include <Engine/Components/Physics/Collider.hpp>
#include <Engine/Components/Physics/CollisionInfo.hpp>

bool IsIntersection(std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2);

CollisionInfo FindCollision(std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2);


