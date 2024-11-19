#include <Engine/Components/Physics/CollisionInfo.hpp>

CollisionInfo::CollisionInfo(const Vector2& a, const Vector2& b, const bool inters) : pointA(a), pointB(b), intersection(inters) {};