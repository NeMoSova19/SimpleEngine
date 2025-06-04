#pragma once
#include <Engine/Core/Vector2.hpp>
#include <Engine/Components/Physics/Collider.hpp>

struct ConvexHull : Collider
{
    void Init(const std::vector<Vector2>& verts);
    void AddVertex(const Vector2& v);

    void OnDraft(Draft&) override;

    Vector2 GetCenter() const;
    std::vector<Vector2> GetVertices() const;
    size_t GetVerticesSize() const;

    CLASSREGISTER1(ConvexHull)
    ADDBASES(ConvexHull, Collider)
    DEFINEVAR(ConvexHull, vertices)
    CLASSREGISTER2(ConvexHull)

private:
    Vector2 center{ Vector2::zero };
    std::vector<Vector2> vertices{ {-100,-100}, {150,-60}, {160, 100}, {0, 160}, {-120,100} };

    void BuildConvexHull();
};