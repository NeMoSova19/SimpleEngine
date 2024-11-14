#pragma once
#include <Engine/Components/Physics/Collider.hpp>
#include <Engine/Components/Physics/CollisionInfo.hpp>

CollisionInfo FindIntersection(std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2);


