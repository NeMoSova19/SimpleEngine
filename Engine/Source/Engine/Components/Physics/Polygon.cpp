#include <Engine/Components/Physics/Polygon.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Core/GameObject.hpp>

void Polygon::Init(const std::vector<Vector2>& verts)
{
    vertices = verts;
}

void Polygon::OnDraft(Draft& draft) {
    if (triggerState)
        draft.SetColor(RGBA::Red);
    else
        draft.SetColor(RGBA::Yellow);

    Vector2 pos = GetGameObject()->transform->GetGlobalPosition();

    draft.DrawLine(vertices[0] + pos, vertices[vertices.size() - 1] + pos);
    for (size_t i = 1; i < vertices.size(); i++)
        draft.DrawLine(vertices[i - 1] + pos, vertices[i] + pos);
};

std::vector<Vector2> Polygon::GetVertices() const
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