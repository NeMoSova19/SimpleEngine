#include <Engine/Components/Physics/Line.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/GameObject.hpp>
#include <numeric>

#define FLT_MAX2          3.402823466e+5F

void Line::Init(const Vector2& pointa, const Vector2& pointb, const bool infa, const bool infb)
{
    pointA = pointa;
    pointB = pointb;
    infA = infa;
    infB = infb;
}

void Line::OnDraft(Draft& draft) {
    draft.SetColor(RGBA::PoisonGreen);
    Vector2 pointa, pointb;
    //if (infA) pointa = GetGlobalInfPointA();
    //else pointa = GetGlobalPointA();
    //if (infB) pointb = GetGlobalInfPointB();
    //else pointb = GetGlobalPointB();

    pointa = GetGlobalPointA();
    pointb = GetGlobalPointB();

    draft.DrawLine(pointa, pointb);
};

Vector2 Line::GetGlobalInfPointA() const {
    Vector2 localA = GetGlobalPointA();
    Vector2 point = localA - GetGlobalPointB();
    float scale = std::trunc(std::numeric_limits<float>::max() / std::max(std::abs(point.x), std::abs(point.y)));
    return { localA.x + point.x * scale, localA.y + point.y * scale };
}

Vector2 Line::GetGlobalInfPointB() const {
    Vector2 localB = GetGlobalPointB();
    Vector2 point = localB - GetGlobalPointA();
    float scale = std::trunc(std::numeric_limits<float>::max() / std::max(std::abs(point.x), std::abs(point.y)));
    return { localB.x + point.x * scale, localB.y + point.y * scale };
}


Vector2 Line::GetGlobalPointA() const {
    return GetGameObject()->transform->GetGlobalPosition() + pointA;
}

Vector2 Line::GetGlobalPointB() const {
    return GetGameObject()->transform->GetGlobalPosition() + pointB;
}

Vector2 Line::getVector() const
{
	return pointB - pointA;
}

Vector2 Line::getNormal() const
{
	return getVector().perpendicular();
}