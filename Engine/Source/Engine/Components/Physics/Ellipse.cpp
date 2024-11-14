#include <Engine/Components/Physics/Ellipse.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/GameObject.hpp>

void Ellipse::Init(const Vector2& center, const Vector2& radius)
{
    this->center = center;
    this->radius = radius;
}

void Ellipse::OnDraft(Draft& draft) {
    draft.SetColor(RGBA::Magenta);
    draft.DrawEllipse(GetGameObject()->transform->GetGlobalPosition() + center, radius.x, radius.y);
};

Vector2 Ellipse::GetGlobalCenter() const {
    return GetGameObject()->transform->GetGlobalPosition() + center;
}

Vector2 Ellipse::GetPointFromAngle(float angle) const {
    const Vector2 ellipseCenter = GetGlobalCenter();
    
    const float cos_a = std::cos(angle);
    const float sin_a = std::sin(angle);

    // Расчет параметров касательной и итоговой точки
    const float tan_t = sin_a / cos_a * (this->radius.x / this->radius.y);
    const float distance_ratio = 1.0f / std::sqrt(1.0f + tan_t * tan_t);

    // Нахождение координат точки
    return Vector2(ellipseCenter.x + std::copysign(radius.x * distance_ratio, cos_a), 
                   ellipseCenter.y - std::copysign(radius.y * tan_t * distance_ratio, sin_a));
}

float Ellipse::GetRadius(float angle) const {
    const float sqradius = GetSquaredRadius(angle);
    return std::sqrt(sqradius);
}

float Ellipse::GetSquaredRadius(float angle) const {
    // Извлекаем косинус и синус угла
    const float cos_a = std::cos(angle);
    const float sin_a = std::sin(angle);

    // Применяем формулу для нахождения радиуса эллипса на заданном угле
    return (radius.x * radius.y) * (radius.x * radius.y) / ((radius.x * sin_a) * (radius.x * sin_a) + (radius.y * cos_a) * (radius.y * cos_a));
}