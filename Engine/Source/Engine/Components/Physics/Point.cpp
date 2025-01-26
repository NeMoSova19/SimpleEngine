#include <Engine/Components/Physics/Point.hpp>
#include <Engine/Components/2D/Transform.hpp>

void Point::OnDraft(Draft& draft)
{
    if (this->triggerState)
        draft.SetColor(RGBA::Red);
    else
        draft.SetColor(RGBA::Amber);

    draft.DrawCircle(GetPosition(), 2, 4);
}

Vector2 Point::GetPosition() const
{
    return GetGameObject()->transform->GetGlobalPosition();
}
