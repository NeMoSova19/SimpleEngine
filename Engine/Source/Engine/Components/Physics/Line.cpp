#include <Engine/Components/Physics/Line.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/GameObject.hpp>

void Line::Init(const Vector2& pointa, const Vector2& pointb, const bool infa, const bool infb)
{
    pointA = pointa;
    pointB = pointb;
    infA = infa;
    infB = infb;
}

void Line::OnDraft(Draft& draft) {
    draft.SetColor(RGBA::PoisonGreen);
    draft.DrawLine(GetGameObject()->transform->GetGlobalPosition() + pointA, GetGameObject()->transform->GetGlobalPosition() + pointB);
};

Vector2 Line::getVector() const
{
	return pointB - pointA;
}

Vector2 Line::getNormal() const
{
	return getVector().perpendicular();
}