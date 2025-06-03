#include <Engine/Components/Physics/Polygon.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Core/GameObject.hpp>

void Polygon::Init(const std::vector<Vector2>& verts)
{
    vertices = verts;
}

void Polygon::OnDraft(Draft& draft) {
    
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