#include <Engine/Components/Physics/Line.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Core/GameObject.hpp>
#include <numeric>
#include <Engine/Components/Camera/Camera.hpp>

void Line::Init(const Vector2& pointa, const Vector2& pointb, const bool infa, const bool infb)
{
    pointA = pointa;
    pointB = pointb;
    infA = infa;
    infB = infb;
}

void Line::OnDraft(Draft& draft) {
    if(this->triggerState)
        draft.SetColor(RGBA::Red);
    else
        draft.SetColor(RGBA::PoisonGreen);

    const Vector2 globalPos = GetGameObject()->transform->GetGlobalPosition();
    draft.DrawLine(globalPos + pointA, globalPos + pointB);
}

void Line::FixedUpdate()
{
    //Vector2 dir = pointB - pointA;
    //dir.SetNormalize();
    //Vector2 step = dir.Perpendicular();
    //pointB += (step*2);
}

Vector2 Line::GetInfPointA() const {
    Vector2 globalPointA = GetPointA();
    Vector2 dir = pointA - pointB;
    dir.SetNormalize();

    Vector2 max = Vector2::max - Vector2(std::abs(globalPointA.x), std::abs(globalPointA.y));
    float d_x = std::clamp(max.x / std::abs(dir.x),0.f, std::numeric_limits<float>::max());
    float d_y = std::clamp(max.y / std::abs(dir.y),0.f, std::numeric_limits<float>::max());
    float d_min = std::min(d_x, d_y);

    return globalPointA + dir * d_min;
}

Vector2 Line::GetInfPointB() const {
    Vector2 globalPointB = GetPointA();
    Vector2 dir = pointB - pointA;
    dir.SetNormalize();

    Vector2 max = Vector2::max - Vector2(std::abs(globalPointB.x), std::abs(globalPointB.y));
    float d_x = std::clamp(max.x / std::abs(dir.x), 0.f, std::numeric_limits<float>::max());
    float d_y = std::clamp(max.y / std::abs(dir.y), 0.f, std::numeric_limits<float>::max());
    float d_min = std::min(d_x, d_y);

    return globalPointB + dir * d_min;
}


Vector2 Line::GetPointA() const {
    return GetGameObject()->transform->GetGlobalPosition() + pointA;
}

Vector2 Line::GetPointB() const {
    return GetGameObject()->transform->GetGlobalPosition() + pointB;
}

Vector2 Line::getVector() const
{
	return pointB - pointA;
}

Vector2 Line::getNormal() const
{
	return getVector().Perpendicular();
}

float Line::GetFuncX(float y)
{
    Vector2 dir = pointB - pointA;
    float k = dir.y / dir.x;
    return (k*pointA.x - pointA.y - y) / k;
}

float Line::GetFuncY(float x)
{
    Vector2 dir = pointB - pointA;
    return dir.y/dir.x*(x - pointA.x) + pointA.y;
}
