#include <Engine/Components/Physics/ConvexHull.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Core/GameObject.hpp>

void ConvexHull::Init(const std::vector<Vector2>& verts)
{
    vertices = verts;
    center = Vector2::zero;
    for (const auto& v : verts)
        center += v;
    center /= static_cast<float>(verts.size());
}

void ConvexHull::OnDraft(Draft& draft) {
    if (triggerState)
        draft.SetColor(RGBA::Red);
    else
        draft.SetColor(RGBA::Yellow);

    Vector2 pos = GetGameObject()->transform->GetGlobalPosition();

    draft.DrawLine(vertices[0] + pos, vertices[vertices.size() - 1] + pos);
    for (size_t i = 1; i < vertices.size(); i++)
        draft.DrawLine(vertices[i - 1] + pos, vertices[i] + pos);
};

Vector2 ConvexHull::GetCenter() const {
    return center + GetGameObject()->transform->GetGlobalPosition();
}

std::vector<Vector2> ConvexHull::GetVertices() const
{
    const Vector2 position{ GetGameObject()->transform->GetGlobalPosition() };
    std::vector<Vector2> verts;
    verts.reserve(vertices.size());

    for (const auto& v : vertices)
    {
        verts.push_back(v + position);
    }

    return verts;
}