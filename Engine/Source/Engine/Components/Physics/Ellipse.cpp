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

Vector2 Ellipse::pointFromAngle(float angle) const {
    const float cos_a = std::cos(angle);
    const float sin_a = std::sin(angle);

    // –асчет параметров касательной и итоговой точки
    const float tan_a = sin_a / cos_a;
    const float tan_t = tan_a * (this->radius.x / this->radius.y);
    const float distance_ratio = 1.0f / std::sqrt(1.0f + tan_t * tan_t);

    // Ќахождение координат точки
    const float x = this->center.x + std::copysign(this->radius.x * distance_ratio, cos_a);
    const float y = this->center.y - std::copysign(this->radius.y * tan_t * distance_ratio, sin_a);

    return Vector2(x, y);
}