#pragma once
#include <Engine/Core/Vector2.hpp>
#include <Engine/Components/Physics/Collider.hpp>

struct Polygon : Collider
{
    std::vector<Vector2> vertices;

    void Init(const std::vector<Vector2>& verts);
    void OnDraft(Draft&) override;

    std::vector<Vector2> GetVertices() const;
    
    CLASSREGISTER1(Polygon)
    ADDBASES(Polygon, Collider)
    DEFINEVAR(Polygon, vertices)
    CLASSREGISTER2(Polygon)
};