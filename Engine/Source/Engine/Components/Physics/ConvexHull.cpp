#include <Engine/Components/Physics/ConvexHull.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Core/GameObject.hpp>

float Cross(const Vector2& O, const Vector2& A, const Vector2& B)
{
    // (A - O) × (B - O) = (A.x - O.x)*(B.y - O.y) - (A.y - O.y)*(B.x - O.x)
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

void ConvexHull::BuildConvexHull()
{
    // Если лиш мало точек, ничего не делаем – они сами по себе выпуклы
    if (vertices.size() <= 2) {
        // Центр – просто среднее (или оставить прежним, если нужно)
        if (!vertices.empty()) {
            Vector2 sum = Vector2::zero;
            for (const auto& p : vertices) {
                sum.x += p.x;
                sum.y += p.y;
            }
            center = sum * (1.0f / vertices.size());
        }
        return;
    }

    // Создадим копию и отсортируем её
    std::vector<Vector2> pts = vertices;
    std::sort(pts.begin(), pts.end(), [](const Vector2& a, const Vector2& b) {
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
        });

    std::vector<Vector2> lower, upper;
    // Строим нижнюю часть
    for (const auto& p : pts) {
        while (lower.size() >= 2 &&
            Cross(lower[lower.size() - 2], lower[lower.size() - 1], p) <= 0) {
            lower.pop_back();
        }
        lower.push_back(p);
    }
    // Строим верхнюю часть
    for (int i = static_cast<int>(pts.size()) - 1; i >= 0; --i) {
        const Vector2& p = pts[i];
        while (upper.size() >= 2 &&
            Cross(upper[upper.size() - 2], upper[upper.size() - 1], p) <= 0) {
            upper.pop_back();
        }
        upper.push_back(p);
    }

    // Объединяем, но верхний и нижний массивы содержат по первой и последней точке дубли
    lower.pop_back();
    upper.pop_back();

    // Итоговая оболочка
    std::vector<Vector2> hull = lower;
    hull.insert(hull.end(), upper.begin(), upper.end());

    // Обновляем vertices новым списком hull
    vertices = hull;

    // Обновляем центр как усреднённые координаты всех вершин hull
    Vector2 sum = Vector2::zero;
    for (const auto& p : vertices) {
        sum.x += p.x;
        sum.y += p.y;
    }
    center = sum * (1.0f / vertices.size());
}

void ConvexHull::Init(const std::vector<Vector2>& verts)
{
    vertices = verts;
    BuildConvexHull();
}

void ConvexHull::AddVertex(const Vector2& v)
{
    vertices.push_back(v);
    BuildConvexHull();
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

size_t ConvexHull::GetVerticesSize() const
{
    return vertices.size();
}
