#pragma once
#include <Engine/Components/Physics/AABB.hpp>
#include <Engine/Components/Physics/Circle.hpp>
#include <Engine/Components/Physics/Ellipse.hpp>
#include <Engine/Components/Physics/Line.hpp>

struct CollisionInfo {
	Vector2 pointA;
	Vector2 pointB;
	bool intersection;

	CollisionInfo(const Vector2& a = Vector2::invalid, const Vector2& b = Vector2::invalid, const bool inters = false);

};

CollisionInfo findIntersection(const Line& line1, const Line& line2);

CollisionInfo findIntersection(const Line& line, const AABB& aabb);

CollisionInfo findIntersection(const Line& line, Circle& circle);

CollisionInfo findIntersection(std::shared_ptr<AABB> aabb, std::shared_ptr<Circle> circle);

CollisionInfo findIntersection(std::shared_ptr<Circle> circle, std::shared_ptr<Ellipse> ellipse);

