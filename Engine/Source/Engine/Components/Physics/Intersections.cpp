#include <Engine/Components/Physics/Intersections.hpp>
#include <Engine/Components/Physics/AABB.hpp>
#include <Engine/Components/Physics/Circle.hpp>
#include <Engine/Components/Physics/Capsule.hpp>
#include <Engine/Components/Physics/Line.hpp>
#include <Engine/Components/Physics/Point.hpp>
#include <Engine/Components/Physics/ConvexHull.hpp>
//#include <Engine/Components/Physics/Polygon.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Core/GameObject.hpp>
#include <numbers>
#include <source_location>
#include <Engine/Debug/PerformanceProfiler.hpp>

///////////////////////////////////////////////////////////////////////////////////////////////////////////////

static constexpr float GJK_EPS = 1e-6f;

static const size_t GJK_MAX_ITER{ 30 };

static const size_t EPA_MAX_VERTS{ 64 };

///////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool AndOrCompare(std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2, size_t hash1, size_t hash2, size_t hashType1, size_t hashType2, std::function<void(std::shared_ptr<Collider>, std::shared_ptr<Collider>)> func) {
    if (hash1 == hashType1 && hash2 == hashType2) {
        func(coll1, coll2);
        return true;
    }
    if (hash1 == hashType2 && hash2 == hashType1) {
        func(coll2, coll1);
        return true;
    }
    return false;
}

bool AndOrCompareBool(std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2, size_t hash1, size_t hash2, size_t hashType1, size_t hashType2, std::function<bool(std::shared_ptr<Collider>, std::shared_ptr<Collider>)> func) {
    if (hash1 == hashType1 && hash2 == hashType2) {
        return func(coll1, coll2);
    }
    if (hash1 == hashType2 && hash2 == hashType1) {
        return func(coll2, coll1);
    }
    return false;
}

template<class T>
size_t GetHashCode() {
    static size_t hash = typeid(T).hash_code();
    return hash;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////



///////////////////////////////////////////////////////////////////////////////////////////////////////////////

static Vector2 SupportCircle(std::shared_ptr<Collider> c, const Vector2& dir) {
    // Центр окружности + нормализованный dir * радиус
    std::shared_ptr<Circle> circle = std::dynamic_pointer_cast<Circle>(c);
    Vector2 norm = dir;
    return circle->GetCenter() + norm.Normalize() * circle->GetRadius();
}

static Vector2 SupportAABB(std::shared_ptr<Collider> box, const Vector2& dir) {
    std::shared_ptr<AABB> aabb = std::dynamic_pointer_cast<AABB>(box);
    // Берём центр, затем экстенты = size * 0.5
    Vector2 ext = aabb->size / 2.0f;
    Vector2 cen = aabb->GetCenter();
    return Vector2{
        cen.x + (dir.x >= 0.0f ? ext.x : -ext.x),
        cen.y + (dir.y >= 0.0f ? ext.y : -ext.y)
    };
}

static Vector2 SupportConvexHull(std::shared_ptr<Collider> hull, const Vector2& dir) {
    std::shared_ptr<ConvexHull> h = std::dynamic_pointer_cast<ConvexHull>(hull);
    // Берём глобальные вершины из hull.GetVertices()
    const std::vector<Vector2> verts = h->GetVertices();
    float maxDot = -std::numeric_limits<float>::infinity();
    Vector2 best{ 0,0 };
    for (const auto& v : verts) {
        float d = v.DotProduct(dir);
        if (d > maxDot) {
            maxDot = d;
            best = v;
        }
    }
    return best;
}

static Vector2 SupportCapsule(std::shared_ptr<Collider> capsule, const Vector2& d) {
    std::shared_ptr<Capsule> cap = std::dynamic_pointer_cast<Capsule>(capsule);
    // 1) Найдём, какой из центров полукругов даёт большую проекцию на d:
    Vector2 centerA = cap->GetCircleACenter(); // одна «половинка» капсулы
    Vector2 centerB = cap->GetCircleBCenter(); // другая «половинка»
    float dotA = centerA.DotProduct(d);
    float dotB = centerB.DotProduct(d);
    // Базовая точка на оси d (либо A, либо B)
    Vector2 basePoint = (dotA > dotB ? centerA : centerB);

    // 2) Добавочный вкладыш от «круга» радиуса r: r * normalize(d)
    // Если d ≈ (0,0), просто вернём один из centers
    float len2 = d.LengthSquared();
    if (len2 < GJK_EPS) {
        return basePoint;
    }
    Vector2 dirNorm = d * (1.0f / std::sqrt(len2));
    return basePoint + dirNorm * cap->GetRadius();
}

static Vector2 SupportLine(std::shared_ptr<Collider> line, const Vector2& dir) {
    std::shared_ptr<Line> l = std::dynamic_pointer_cast<Line>(line);
    // Линия: возвращаем один из концов, в зависимости от знака proj
    Vector2 pA = l->GetPointA();
    Vector2 pB = l->GetPointB();
    float dpA = pA.DotProduct(dir);
    float dpB = pB.DotProduct(dir);
    if (abs(dpA - dpB) < GJK_EPS) return (pA + pB) / 2.f;
    return (dpA > dpB) ? pA : pB;
}

static Vector2 SupportPoint(std::shared_ptr<Collider> point, const Vector2& dir) {
    std::shared_ptr<Point> pt = std::dynamic_pointer_cast<Point>(point);
    return pt->GetPosition();
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////



///////////////////////////////////////////////////////////////////////////////////////////////////////////////

static Vector2 SupportMinkowski(
    std::shared_ptr<Collider> colA, std::function<Vector2(std::shared_ptr<Collider>, Vector2)> supportA,
    std::shared_ptr<Collider> colB, std::function<Vector2(std::shared_ptr<Collider>, Vector2)> supportB,
    const Vector2& dir)
{
    return supportA(colA, dir) - supportB(colB, -dir);
}

static bool HandleSimplex(std::vector<Vector2>& simplex, Vector2& dir) {
    // Двухточечный случай
    if (simplex.size() == 2) {
        Vector2 A = simplex[1];
        Vector2 B = simplex[0];
        Vector2 AB = B - A;
        Vector2 AO = -A;

        float abLenSqr = AB.LengthSquared();
        if (abLenSqr < GJK_EPS) {
            // Вырожденный отрезок: оставляем A
            simplex.resize(1);
            simplex[0] = A;
            dir = Vector2{ 1.0f, 0.0f };
            return false;
        }

        // Находим ближайшую точку на отрезке AB к Origin
        float t = std::clamp(AO.DotProduct(AB) / abLenSqr, 0.0f, 1.0f);
        Vector2 closest = A + AB * t;
        dir = -closest;

        if (t < GJK_EPS) {
            // Ближайшая точка — A
            simplex.resize(1);
            simplex[0] = A;
        }
        else if (t > 1.0f - GJK_EPS) {
            // Ближайшая точка — B
            simplex.resize(1);
            simplex[0] = B;
        }
        else {
            // Внутри отрезка: сохраняем оба конца
            simplex.resize(2);
            simplex[0] = B;
            simplex[1] = A;
        }

        return false;
    }

    // Трёхточечный случай
    if (simplex.size() == 3) {
        Vector2 A = simplex[2];
        Vector2 B = simplex[1];
        Vector2 C = simplex[0];
        Vector2 AO = -A;

        Vector2 AB = B - A;
        Vector2 AC = C - A;
        Vector2 BC = C - B;

        float abLenSqr = AB.LengthSquared();
        float acLenSqr = AC.LengthSquared();
        float bcLenSqr = BC.LengthSquared();

        // Если треугольник вырожден (одно из ребер почти ноль)
        if (abLenSqr < GJK_EPS || acLenSqr < GJK_EPS || bcLenSqr < GJK_EPS) {
            // Выбираем самое длинное ребро и сворачиваемся к двухточечному случаю
            if (abLenSqr >= acLenSqr && abLenSqr >= bcLenSqr) {
                // ребро AB
                simplex.resize(2);
                simplex[0] = B;
                simplex[1] = A;
            }
            else if (acLenSqr >= abLenSqr && acLenSqr >= bcLenSqr) {
                // ребро AC
                simplex.resize(2);
                simplex[0] = C;
                simplex[1] = A;
            }
            else {
                // ребро BC
                simplex.resize(2);
                simplex[0] = C;
                simplex[1] = B;
            }
            // После редукции к 2 точкам, рекурсивно обработаем как size == 2
            return HandleSimplex(simplex, dir);
        }

        // Нормаль к AB (внутренняя)
        Vector2 abPerp{ AB.y, -AB.x };
        if (abPerp.DotProduct(AC) > 0.0f) {
            abPerp = -abPerp;
        }
        if (abPerp.DotProduct(AO) > 0.0f) {
            // Origin за AB: удаляем C → {B, A}
            simplex.resize(2);
            simplex[0] = B;
            simplex[1] = A;
            dir = abPerp;
            return false;
        }

        // Нормаль к AC (внутренняя)
        Vector2 acPerp{ -AC.y, AC.x };
        if (acPerp.DotProduct(AB) > 0.0f) {
            acPerp = -acPerp;
        }
        if (acPerp.DotProduct(AO) > 0.0f) {
            // Origin за AC: удаляем B → {C, A}
            simplex.resize(2);
            simplex[0] = C;
            simplex[1] = A;
            dir = acPerp;
            return false;
        }

        // Если ни AB, ни AC не отсекают Origin, значит Origin внутри треугольника
        return true;
    }

    // size <= 1
    return false;
}

static bool GJKIntersectForEPA(
    std::shared_ptr<Collider> colA, std::function<Vector2(std::shared_ptr<Collider>, Vector2)> supportA,
    std::shared_ptr<Collider> colB, std::function<Vector2(std::shared_ptr<Collider>, Vector2)> supportB,
    std::vector<Vector2>& outSimplex)
{
    outSimplex.clear();
    Vector2 dir = Vector2{ 1.0f, 0.0f };

    Vector2 support = SupportMinkowski(colA, supportA, colB, supportB, dir);
    outSimplex.push_back(support);
    dir = -support;

    for (int iter = 0; iter < GJK_MAX_ITER; ++iter) {
        support = SupportMinkowski(colA, supportA, colB, supportB, dir);
        if (support.DotProduct(dir) <= 0) {
            return false;
        }
        outSimplex.push_back(support);
        if (HandleSimplex(outSimplex, dir)) {
            return true;
        }
    }
    return false;
}

static bool GJKIntersect(
    std::shared_ptr<Collider> colA, std::function<Vector2(std::shared_ptr<Collider>, Vector2)> supportA,
    std::shared_ptr<Collider> colB, std::function<Vector2(std::shared_ptr<Collider>, Vector2)> supportB)
{
    std::vector<Vector2> outSimplex;
    Vector2 dir{ 1.0f, 0.0f };

    Vector2 support = SupportMinkowski(colA, supportA, colB, supportB, dir);
    outSimplex.push_back(support);
    dir = -support;

    for (int iter = 0; iter < GJK_MAX_ITER; ++iter) {
        support = SupportMinkowski(colA, supportA, colB, supportB, dir);
        if (support.DotProduct(dir) <= 0) {
            return false;
        }
        outSimplex.push_back(support);
        if (HandleSimplex(outSimplex, dir)) {
            return true;
        }
    }
    return false;
}

struct EPAResult {
    Vector2 normal{ 0.0f, 0.0f };
    float   depth{ 0.0f };
};


static EPAResult EPA(
    std::shared_ptr<Collider> colA, std::function<Vector2(std::shared_ptr<Collider>, Vector2)> supportA,
    std::shared_ptr<Collider> colB, std::function<Vector2(std::shared_ptr<Collider>, Vector2)> supportB,
    std::vector<Vector2> simplex)
{
    // Полигона представление:
    std::vector<Vector2> poly = simplex;

    for (int iter = 0; iter < EPA_MAX_VERTS; ++iter) {
        // 1) Найдём ближайшее ребро к началу координат
        float minDist = std::numeric_limits<float>::infinity();
        size_t closestIndex = 0;
        Vector2 closestNormal{ 0.0f, 0.0f };

        for (size_t i = 0; i < poly.size(); ++i) {
            size_t j = (i + 1) % poly.size();
            Vector2 a = poly[i];
            Vector2 b = poly[j];
            Vector2 edge = b - a;
            // Нормаль (перпендикуляр "наружу"): возьмём перпендикуляр edge и нормализуем
            Vector2 normal = edge.Perpendicular().Normalize();
            // Проверим, что нормаль действительно указывает наружу: distance>0
            float distToOrigin = normal.DotProduct(a);
            if (distToOrigin < 0.0f) {
                normal = -normal;
                distToOrigin = normal.DotProduct(a);
            }
            if (distToOrigin < minDist) {
                minDist = distToOrigin;
                closestNormal = normal;
                closestIndex = j;
            }
        }

        // 2) Получим новую опорную точку вдоль этой нормали
        
        Vector2 p = SupportMinkowski(colA, supportA, colB, supportB, closestNormal);
        float d = p.DotProduct(closestNormal);

        // 3) Если нет существенного улучшения (в пределах epsilon), остановка
        if (d - minDist < GJK_EPS) {
            return { closestNormal, d };
        }

        // 4) Иначе вставляем новую точку в полигон перед closestIndex
        poly.insert(poly.begin() + closestIndex, p);
    }

    // Если не сошлось, вернём нулевую коллизию
    return { Vector2::zero, 0.0f };
}

static void findCollisionGJK(
    std::shared_ptr<Collider> a, std::function<Vector2(std::shared_ptr<Collider>, Vector2)> supportA,
    std::shared_ptr<Collider> b, std::function<Vector2(std::shared_ptr<Collider>, Vector2)> supportB
)
{
    std::vector<Vector2> simplex;
    if (!GJKIntersectForEPA(a, supportA, b, supportB, simplex)) return;

    EPAResult er = EPA(a, supportA, b, supportB, simplex);
    if (er.depth <= 0.0f) return;
    
    CollisionInfoForCollider ciA, ciB;
    ciA.thisCollider = a;
    ciA.otherCollider = b;
    ciA.normal = er.normal * -1.0f; // коллизионная нормаль для A
    ciA.depth = er.depth;

    ciB.thisCollider = b;
    ciB.otherCollider = a;
    ciB.normal = er.normal; // коллизионная нормаль для B
    ciB.depth = er.depth;

    Collider::collisionQueue.push({ ciA, ciB });
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////



///////////////////////////////////////////////////////////////////////////////////////////////////////////////

// ok
inline bool Point_AABB(Vector2 const& point, Vector2 const& top_left, Vector2 const& bottom_right) {
    return
        point.x >= top_left.x && point.x <= bottom_right.x
        &&
        point.y >= top_left.y && point.y <= bottom_right.y;
}

// ok
inline bool Point_Circle(Vector2 const& point, Vector2 const& pos1, float r1) {
    return (point - pos1).LengthSquared() <= r1 * r1;
}

// ok
inline bool Point_Capsule(Vector2 const& point, Vector2 const& circleA, Vector2 const& circleB, float r) {
    if (Point_Circle(point, circleA, r)) return true;
    if (Point_Circle(point, circleB, r)) return true;
    if (circleA.x == circleB.x) // vertical
    {
        if (Point_AABB(point, circleA + Vector2(-r, 0), circleB + Vector2(r, 0))) return true;
    }
    else
    {
        if (Point_AABB(point, circleA + Vector2(0, -r), circleB + Vector2(0, r))) return true;
    }
    return false;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////

// ok
inline bool Line_Line(Vector2 const& line1A, Vector2 const& line1B, Vector2 const& line2A, Vector2 const& line2B) 
{
    Vector2 dir1 = line1B - line1A;
    Vector2 dir2 = line2B - line2A;

    float d1 = dir1.x * dir2.x;
    float d2 = dir1.y * dir2.x;
    float d3 = dir1.x * dir2.y;

    float x = (d1 * (line2A.y - line1A.y) + d2 * line1A.x - d3 * line2A.x) / (d2 - d3);
    float y = (dir1.y / dir1.x) * (x - line1A.x) + line1A.y;

    Vector2 point(x, y);
    Vector2 dir31 = point - line1A;
    Vector2 dir32 = point - line2A;

    float i = dir31.DotProduct(dir1) / dir1.LengthSquared();
    float j = dir32.DotProduct(dir2) / dir2.LengthSquared();

    return (i >= 0 && i <= 1.f && j >= 0 && j <= 1.f);
}

// ok
inline bool Line_Line(Vector2 const& line1A, Vector2 const& line1B,
    Vector2 const& line2A, Vector2 const& line2B,
    Vector2& contact)
{
    // Направляющие векторы отрезков
    Vector2 R = line1B - line1A;
    Vector2 S = line2B - line2A;

    // Вычисляем детерминант (кросс R × S)
    float denom = R.x * S.y - R.y * S.x;

    // Если denom == 0, прямые параллельны или коллинеарны – считаем, что пересечения нет.
    if (std::abs(denom) < 1e-6f) {
        return false;
    }

    // Вектор от начала первой прямой до начала второй
    Vector2 diff = line2A - line1A;

    // Параметр t для первой линии и u для второй
    float t = (diff.x * S.y - diff.y * S.x) / denom;
    float u = (diff.x * R.y - diff.y * R.x) / denom;

    // Проверяем, что параметры лежат в отрезках [0,1]
    if (t < 0.0f || t > 1.0f || u < 0.0f || u > 1.0f) {
        return false;
    }

    // Находим точку пересечения P + R * t
    contact.x = line1A.x + R.x * t;
    contact.y = line1A.y + R.y * t;
    return true;
}




// ok
inline bool Line_AABB(Vector2 const& lineA, Vector2 const& lineB, Vector2 const& top_left, Vector2 const& bottom_right) {
    if (Line_Line(lineA, lineB, top_left, { top_left.x, bottom_right.y })) return true;
    if (Line_Line(lineA, lineB, top_left, { bottom_right.x, top_left.y })) return true;
    if (Line_Line(lineA, lineB, bottom_right, { top_left.x, bottom_right.y })) return true;
    if (Line_Line(lineA, lineB, bottom_right, { bottom_right.x, top_left.y })) return true;
    return false;
}

// ok
inline bool Line_Circle(Vector2 const& lineA, Vector2 const& lineB, Vector2 const& pos1, float r1) {
    Vector2 dir = lineB - lineA;
    Vector2 v = pos1 - lineA;

    float t = std::clamp(v.DotProduct(dir) / dir.LengthSquared(), 0.f, 1.f);

    Vector2 closest_point = lineA + dir * t;

    Vector2 diff = closest_point - pos1;
    return diff.LengthSquared() <= r1 * r1;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////

// ok
inline bool AABB_AABB(Vector2 const& top_left1, Vector2 const& bottom_right1, Vector2 const& top_left2, Vector2 const& bottom_right2) {
    return
        bottom_right1.x >= top_left2.x && top_left1.x <= bottom_right2.x
        &&
        bottom_right1.y >= top_left2.y && top_left1.y <= bottom_right2.y;
}

// ok
inline bool AABB_Circle(Vector2 const& top_left, Vector2 const& bottom_right, Vector2 const& center, float r) {
    Vector2 closest =
    {
        std::clamp(center.x, top_left.x, bottom_right.x),
        std::clamp(center.y, top_left.y, bottom_right.y)
    };

    return (center - closest).LengthSquared() <= r * r;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////

// ok
inline bool Circle_Circle(Vector2 const& pos1, Vector2 const& pos2, float r1, float r2) {
    return (pos2 - pos1).LengthSquared() <= std::powf(r1 + r2, 2.f);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////

// Функция пересечения SAT (WIP)
inline bool ConvexHull_ConvexHull(std::vector<Vector2> const& vertsA, std::vector<Vector2> const& vertsB)
{
    // Лямбда для проверки разделяющей оси по векторам вершины->следующая вершина
    auto testEdges = [&](const std::vector<Vector2>& verts1, const std::vector<Vector2>& verts2) {
        size_t count1 = verts1.size();
        for (size_t i = 0; i < count1; ++i)
        {
            // Берём два смежных ребра: current -> next
            Vector2 p1 = verts1[i];
            Vector2 p2 = verts1[(i + 1) % count1];
            Vector2 edge = p2 - p1;

            // Нормаль к ребру (любое направление; мы просто проецируем на неё обе фигуры)
            Vector2 axis(-edge.y, edge.x);

            // Проекция первого многоугольника на ось
            float minA = FLT_MAX;
            float maxA = -FLT_MAX;
            for (const auto& v : verts1)
            {
                float proj = v.DotProduct(axis);
                minA = std::min(minA, proj);
                maxA = std::max(maxA, proj);
            }

            // Проекция второго многоугольника на ту же ось
            float minB = FLT_MAX;
            float maxB = -FLT_MAX;
            for (const auto& v : verts2)
            {
                float proj = v.DotProduct(axis);
                minB = std::min(minB, proj);
                maxB = std::max(maxB, proj);
            }

            // Если интервалы проекций не пересекаются, значит между многоугольниками
            // есть разделяющая ось, следовательно, пересечение отсутствует:
            if (maxA < minB || maxB < minA)
            {
                return false;
            }
        }
        return true;
        };

    // Применяем SAT: проверяем оси от полигон A, затем от полигона B
    if (!testEdges(vertsA, vertsB)) return false;
    if (!testEdges(vertsB, vertsA)) return false;

    // Если ни одна ось не «разделяет» объекты, значит, есть пересечение
    return true;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////



///////////////////////////////////////////////////////////////////////////////////////////////////////////////

// Point - AABB (ok)
void isIntersection(std::shared_ptr<Point> p, std::shared_ptr<AABB> aabb) {
    if (!Point_AABB(p->GetPosition(), aabb->GetTopLeft(), aabb->GetBottomRight())) return;
    Collider::triggerQueue.emplace(aabb, p);
    Collider::triggerQueue.emplace(p, aabb);
}

// Point - Circle (ok)
void isIntersection(std::shared_ptr<Point> p, std::shared_ptr<Circle> c) {
    if (!Point_Circle(p->GetPosition(), c->GetCenter(), c->GetRadius())) return;
    Collider::triggerQueue.emplace(c, p);
    Collider::triggerQueue.emplace(p, c);
}

// Point - Capsule (ok)
void isIntersection(std::shared_ptr<Point> p, std::shared_ptr<Capsule> c) {
    if (!Point_Capsule(p->GetPosition(), c->GetCircleACenter(), c->GetCircleBCenter(), c->GetRadius())) return;
    Collider::triggerQueue.emplace(c, p);
    Collider::triggerQueue.emplace(p, c);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////

// Line - Circle (ok)
void isIntersection(std::shared_ptr<Line> line, std::shared_ptr<Circle> c1) {
    if (!Line_Circle(line->GetPointA(), line->GetPointB(), c1->GetCenter(), c1->GetRadius())) return;
    Collider::triggerQueue.emplace(c1, line);
    Collider::triggerQueue.emplace(line, c1);
}

// Line - AABB (ok)
void isIntersection(std::shared_ptr<Line> line, std::shared_ptr<AABB> aabb) {
    if (!Line_AABB(line->GetPointA(), line->GetPointB(), aabb->GetTopLeft(), aabb->GetBottomRight())) return;
    Collider::triggerQueue.emplace(aabb, line);
    Collider::triggerQueue.emplace(line, aabb);
}

// Line - Capsule (ok)
void isIntersection(std::shared_ptr<Line> line, std::shared_ptr<Capsule> caps) {
    Vector2 center1 = caps->GetCircleACenter();
    Vector2 center2 = caps->GetCircleBCenter();
    float r1 = caps->GetRadius();
    Vector2 top_left1 = caps->GetAABBTopLeft();
    Vector2 bottom_right1 = caps->GetAABBBottomRight();
    Vector2 line_a = line->GetPointA();
    Vector2 line_b = line->GetPointB();

    if (Line_Circle(line_a, line_b, center1, r1)) {
        Collider::triggerQueue.emplace(caps, line);
        Collider::triggerQueue.emplace(line, caps);
        return;
    }
    if (Line_Circle(line_a, line_b, center2, r1)) {
        Collider::triggerQueue.emplace(caps, line);
        Collider::triggerQueue.emplace(line, caps);
        return;
    }
    if (Line_AABB(line_a, line_b, top_left1, bottom_right1)) {
        Collider::triggerQueue.emplace(caps, line);
        Collider::triggerQueue.emplace(line, caps);
        return;
    }
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////

// AABB - AABB (ok)
void isIntersection(std::shared_ptr<AABB> aabb1, std::shared_ptr<AABB> aabb2) {
    if (!AABB_AABB(aabb1->GetTopLeft(), aabb1->GetBottomRight(), aabb2->GetTopLeft(), aabb2->GetBottomRight())) return;
    Collider::triggerQueue.emplace(aabb1, aabb2);
    Collider::triggerQueue.emplace(aabb2, aabb1);
}

// AABB - Circle (ok)
void isIntersection(std::shared_ptr<AABB> aabb, std::shared_ptr<Circle> c) {
    if (!AABB_Circle(aabb->GetTopLeft(), aabb->GetBottomRight(), c->GetCenter(), c->GetRadius())) return;
    Collider::triggerQueue.emplace(aabb, c);
    Collider::triggerQueue.emplace(c, aabb);
}

// AABB - Capsule (ok)
void isIntersection(std::shared_ptr<AABB> aabb, std::shared_ptr<Capsule> caps) {
    Vector2 center1 = caps->GetCircleACenter();
    Vector2 center2 = caps->GetCircleBCenter();
    float r1 = caps->GetRadius();
    Vector2 top_left1 = caps->GetAABBTopLeft();
    Vector2 bottom_right1 = caps->GetAABBBottomRight();
    Vector2 top_left2 = aabb->GetTopLeft();
    Vector2 bottom_right2 = aabb->GetBottomRight();

    if (AABB_Circle(top_left2, bottom_right2, center1, r1)) {
        Collider::triggerQueue.emplace(caps, aabb);
        Collider::triggerQueue.emplace(aabb, caps);
        return;
    }
    if (AABB_Circle(top_left2, bottom_right2, center2, r1)) {
        Collider::triggerQueue.emplace(caps, aabb);
        Collider::triggerQueue.emplace(aabb, caps);
        return;
    }
    if (AABB_AABB(top_left2, bottom_right2, top_left1, bottom_right1)) {
        Collider::triggerQueue.emplace(caps, aabb);
        Collider::triggerQueue.emplace(aabb, caps);
        return;
    }
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////

// Circle - Circle (ok)
void isIntersection(std::shared_ptr<Circle> c1, std::shared_ptr<Circle> c2) {
    if (!Circle_Circle(c1->GetCenter(), c2->GetCenter(), c1->GetRadius(), c2->GetRadius())) return;
    Collider::triggerQueue.emplace(c1, c2);
    Collider::triggerQueue.emplace(c2, c1);
}

// Circle - Capsule (ok)
void isIntersection(std::shared_ptr<Circle> c, std::shared_ptr<Capsule> caps) {
    Vector2 center1 = caps->GetCircleACenter();
    Vector2 center2 = caps->GetCircleBCenter();
    Vector2 center3 = c->GetCenter();
    float r1 = caps->GetRadius();
    float r3 = c->GetRadius();
    Vector2 top_left = caps->GetAABBTopLeft();
    Vector2 bottom_right = caps->GetAABBBottomRight();

    if (Circle_Circle(center1, center3, r1, r3)) {
        Collider::triggerQueue.emplace(caps, c);
        Collider::triggerQueue.emplace(c, caps);
        return;
    }
    if (Circle_Circle(center2, center3, r1, r3)) {
        Collider::triggerQueue.emplace(caps, c);
        Collider::triggerQueue.emplace(c, caps);
        return;
    }
    if (AABB_Circle(top_left, bottom_right, center3, r3)) {
        Collider::triggerQueue.emplace(caps, c);
        Collider::triggerQueue.emplace(c, caps);
        return;
    }
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////

// Capsule - Capsule
void isIntersection(std::shared_ptr<Capsule> caps1, std::shared_ptr<Capsule> caps2) {
    Vector2 center11 = caps1->GetCircleACenter();
    Vector2 center12 = caps1->GetCircleBCenter();
    Vector2 center21 = caps2->GetCircleACenter();
    Vector2 center22 = caps2->GetCircleBCenter();
    float r1 = caps1->GetRadius();
    float r2 = caps2->GetRadius();
    Vector2 top_left1 = caps1->GetAABBTopLeft();
    Vector2 bottom_right1 = caps1->GetAABBBottomRight();
    Vector2 top_left2 = caps2->GetAABBTopLeft();
    Vector2 bottom_right2 = caps2->GetAABBBottomRight();

    if (Circle_Circle(center11, center21, r1, r2)) {
        Collider::triggerQueue.emplace(caps1, caps2);
        Collider::triggerQueue.emplace(caps2, caps1);
        return;
    }
    if (Circle_Circle(center11, center22, r1, r2)) {
        Collider::triggerQueue.emplace(caps1, caps2);
        Collider::triggerQueue.emplace(caps2, caps1);
        return;
    }
    if (Circle_Circle(center12, center21, r1, r2)) {
        Collider::triggerQueue.emplace(caps1, caps2);
        Collider::triggerQueue.emplace(caps2, caps1);
        return;
    }
    if (Circle_Circle(center12, center22, r1, r2)) {
        Collider::triggerQueue.emplace(caps1, caps2);
        Collider::triggerQueue.emplace(caps2, caps1);
        return;
    }
    if (AABB_AABB(top_left1, bottom_right1, top_left2, bottom_right2)) {
        Collider::triggerQueue.emplace(caps1, caps2);
        Collider::triggerQueue.emplace(caps2, caps1);
        return;
    }
    if (AABB_Circle(top_left1, bottom_right1, center21, r2)) {
        Collider::triggerQueue.emplace(caps1, caps2);
        Collider::triggerQueue.emplace(caps2, caps1);
        return;
    }
    if (AABB_Circle(top_left1, bottom_right1, center22, r2)) {
        Collider::triggerQueue.emplace(caps1, caps2);
        Collider::triggerQueue.emplace(caps2, caps1);
        return;
    }
    if (AABB_Circle(top_left2, bottom_right2, center11, r1)) {
        Collider::triggerQueue.emplace(caps1, caps2);
        Collider::triggerQueue.emplace(caps2, caps1);
        return;
    }
    if (AABB_Circle(top_left2, bottom_right2, center12, r1)) {
        Collider::triggerQueue.emplace(caps1, caps2);
        Collider::triggerQueue.emplace(caps2, caps1);
        return;
    }
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////

// ConvexHull - ConvexHull not tested
void isIntersection(std::shared_ptr<ConvexHull> hall1, std::shared_ptr<ConvexHull> hall2) {    
    if (hall1->GetVerticesSize() + hall1->GetVerticesSize() <= 20)
        { if (!ConvexHull_ConvexHull(hall1->GetVertices(), hall2->GetVertices())) return; }
    else
        if (!GJKIntersect(hall1, SupportConvexHull, hall2, SupportConvexHull)) return;
    Collider::triggerQueue.emplace(hall1, hall2);
    Collider::triggerQueue.emplace(hall2, hall1);
}

// not tested
void isIntersection(std::shared_ptr<ConvexHull> hall, std::shared_ptr<Point> point) {
    if (!GJKIntersect(hall, SupportConvexHull, point, SupportPoint)) return;
    Collider::triggerQueue.emplace(hall, point);
    Collider::triggerQueue.emplace(point, hall);
}

// not tested
void isIntersection(std::shared_ptr<ConvexHull> hall, std::shared_ptr<Line> line) {
    if (!GJKIntersect(hall, SupportConvexHull, line, SupportLine)) return;
    Collider::triggerQueue.emplace(hall, line);
    Collider::triggerQueue.emplace(line, hall);
}

// not tested
void isIntersection(std::shared_ptr<ConvexHull> hall, std::shared_ptr<AABB> aabb) {
    if (!GJKIntersect(hall, SupportConvexHull, aabb, SupportAABB)) return;
    Collider::triggerQueue.emplace(hall, aabb);
    Collider::triggerQueue.emplace(aabb, hall);
}

// not tested
void isIntersection(std::shared_ptr<ConvexHull> hall, std::shared_ptr<Circle> circle) {
    if (!GJKIntersect(hall, SupportConvexHull, circle, SupportCircle)) return;
    Collider::triggerQueue.emplace(hall, circle);
    Collider::triggerQueue.emplace(circle, hall);
}

// not tested
void isIntersection(std::shared_ptr<ConvexHull> hall, std::shared_ptr<Capsule> capsule) {
    if (!GJKIntersect(hall, SupportConvexHull, capsule, SupportCapsule)) return;
    Collider::triggerQueue.emplace(hall, capsule);
    Collider::triggerQueue.emplace(capsule, hall);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////


/*
P = point
L = line
R = aabb
C = circle
E = capsule

E - E | ok
E - C | ok
E - R | ok
E - P | ok
E - L | ok
      
C - C | ok
C - R | ok
C - P | ok
C - L | ok
      
R - R | ok
R - P | ok
R - L | ok

*/


//void Line_Circle_Collision(Vector2 const& linePointA, Vector2 const& linePointB, Vector2 const& circleCenter, float circleRadius)
//{
//    Vector2 dir = linePointB - linePointA;
//    Vector2 v = circleCenter - linePointA;
//
//    float t = std::clamp(v.DotProduct(dir) / dir.LengthSquared(), 0.f, 1.f);
//
//    Vector2 closest_point = linePointA + dir * t;
//
//    Vector2 diff = closest_point - circleCenter;
//    if (diff.LengthSquared() > circleRadius * circleRadius) return; // если ближайшая точка вне круга 
//
//    float len = (closest_point - circleCenter).Length();
//    Vector2 norm = (closest_point - circleCenter) / len;
//
//    ci.pointA = closest_point;
//    ci.pointB = circleCenter;
//    ci.directionA = norm * (circleRadius - len);
//    ci.directionB = -norm * (circleRadius - len);
//    ci.intersection = true;
//
//    return ci;
//}

//CollisionInfo Line_AABB_collision(Vector2 const& lineA, Vector2 const& lineB, Vector2 const& top_left, Vector2 const& bottom_right)
//{
//    CollisionInfo ci;
//
//    std::vector<Vector2> points;
//    Vector2 contact;
//    Vector2 contact_edge_point_A;
//    Vector2 contact_edge_point_B;
//
//    if (Line_Line(lineA, lineB, top_left, { top_left.x, bottom_right.y }, contact)) {
//        points.push_back(contact);
//        contact_edge_point_A = { top_left.x, bottom_right.y };
//        contact_edge_point_B = top_left;
//    }
//    if (Line_Line(lineA, lineB, top_left, { bottom_right.x, top_left.y }, contact)) {
//        points.push_back(contact);
//        contact_edge_point_A = top_left;
//        contact_edge_point_B = { bottom_right.x, top_left.y };
//    }
//    if (Line_Line(lineA, lineB, bottom_right, { top_left.x, bottom_right.y }, contact)) {
//        points.push_back(contact);
//        contact_edge_point_A = bottom_right;
//        contact_edge_point_B = { top_left.x, bottom_right.y };
//    }
//    if (Line_Line(lineA, lineB, bottom_right, { bottom_right.x, top_left.y }, contact)) {
//        points.push_back(contact);
//        contact_edge_point_A = { bottom_right.x, top_left.y };
//        contact_edge_point_B = bottom_right;
//    }
//    if (points.empty()) {
//        return ci;
//    }
//
//    Vector2 norm_perp;
//    float norm_dist{ 0 };
//    Vector2 rect_center = (bottom_right - top_left) / 2 - lineA;
//
//    if (points.size() == 1) {
//        contact = points[0];
//        norm_perp = (contact_edge_point_B - contact_edge_point_A).Perpendicular().Normalize();
//        Vector2 pointA_proj = (lineA - contact_edge_point_A);
//        Vector2 pointB_proj = (lineB - contact_edge_point_A);
//        Vector2 contactP_proj = (contact - contact_edge_point_A);
//
//        float l_a = pointA_proj.DotProduct(norm_perp);
//        float l_b = pointB_proj.DotProduct(norm_perp);
//        float l_c = contactP_proj.DotProduct(norm_perp);
//
//        norm_dist = std::min(std::abs(l_a - l_c), std::abs(l_b - l_c));
//    }
//    else if (points.size() == 2) {
//        Vector2 perpendicular = (lineB - lineA).Perpendicular();
//        Vector2 rect_points[4] = { top_left, {bottom_right.x, top_left.y}, bottom_right, {top_left.x, bottom_right.y} };
//
//        for (int i = 0; i < 4; i++)
//        {
//            rect_points[i] -= lineA;
//        }
//        int sign = std::signbit(rect_center.DotProduct(perpendicular)) ? 1 : -1;
//        int far_point_n{ 0 };
//        float far_dist{ 0 };
//        for (int i = 0; i < 4; i++)
//        {
//            float project = rect_points[i].DotProduct(perpendicular);
//            if (std::signbit(sign) == std::signbit(project)) {
//                if (std::abs(project) >= std::abs(far_dist)) {
//                    far_dist = project;
//                    far_point_n = i;
//                }
//            }
//        }
//        contact = (points[0] + points[1]) / 2;
//        norm_perp = perpendicular.Normalize();
//        norm_dist = far_dist / perpendicular.Length();
//    }
//    ci.directionA = norm_perp * norm_dist; // line
//    ci.directionB = -norm_perp * norm_dist; // rect
//    ci.pointA = contact; // line
//    ci.pointB = rect_center + lineA; // rect
//    ci.intersection = true;
//
//    return ci;
//}





///////////////////////////////////////////////////////////////////////////////////////////////////////////////

// wip 
void findCollision(std::shared_ptr<Point>, std::shared_ptr<Line> line) {
    
};

// wip
void findCollision(std::shared_ptr<Point> point, std::shared_ptr<AABB> aabb)
{
    if (Point_AABB(point->GetPosition(), aabb->GetTopLeft(), aabb->GetBottomRight())) {
        ///...
    }
    return;
};

// wip
void findCollision(std::shared_ptr<Point> point, std::shared_ptr<Circle> circle)
{

    if (Point_Circle(point->GetPosition(), circle->GetCenter(), circle->GetRadius())) {
        ///...
    }
    return;
};

// wip
void findCollision(std::shared_ptr<Point> point, std::shared_ptr<Capsule> capsule)
{
    if (Point_Capsule(point->GetPosition(), capsule->GetCircleACenter(), capsule->GetCircleBCenter(), capsule->GetRadius())) {
        ///...
    }
    return;
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////

// ??? wip
void findCollision(std::shared_ptr<Line> line1, std::shared_ptr<Line> line2)
{
    // Получение направляющих и нормалей для обеих линий
    const Vector2 line1Normal = line1->getNormal();

    const Vector2 line2Vector = line2->getVector();
    const Vector2 line2Normal = line2->getNormal();

    const Vector2 l2pA_l1pA = line1->pointA - line2->pointA;

    // Проверка, параллельны ли линии
    const float d = line2Vector.DotProduct(line1Normal);
    if (d == 0) {
        return; // Линии параллельны, пересечения нет
    }

    // Вычисляем параметры t и u
    const float t = l2pA_l1pA.DotProduct(line1Normal) / d;
    const float u = l2pA_l1pA.DotProduct(line2Normal) / d;

    // Проверка для отрезков
    if (!line1->infA && !line1->infB && !line2->infA && !line2->infB) {
        if (t >= 0 && t <= 1 && u >= 0 && u <= 1) {
            Vector2 point = line2->pointA + (line2Vector * t);
            return;// CollisionInfo(point, point, true);
        }
        return;
    }

    // Проверка для линии и лучей
    const bool t_in_bounds = (line1->infA || t >= 0) && (line1->infB || t <= 1);
    const bool u_in_bounds = (line2->infA || u >= 0) && (line2->infB || u <= 1);

    // Если пересечение лежит в допустимых пределах для обоих направлений
    if (t_in_bounds && u_in_bounds) {
        Vector2 point = line2->pointA + (line2Vector * t);
        return; //CollisionInfo(point, point, true);
    }

    return; // Пересечения нет в пределах линий
}

// ok
void findCollision(std::shared_ptr<Line> line, std::shared_ptr<AABB> aabb)
{
    CollisionInfoForCollider ciA, ciB;

    Vector2 lineA = line->GetPointA();
    Vector2 lineB = line->GetPointB();
    Vector2 top_left = aabb->GetTopLeft();
    Vector2 bottom_right = aabb->GetBottomRight();

    std::vector<Vector2> points; points.reserve(4);
    Vector2 contact;
    Vector2 contact_edge_point_A;
    Vector2 contact_edge_point_B;

    if (Line_Line(lineA, lineB, top_left, { top_left.x, bottom_right.y }, contact)) {
        points.push_back(contact);
        contact_edge_point_A = { top_left.x, bottom_right.y };
        contact_edge_point_B = top_left;
    }
    if (Line_Line(lineA, lineB, top_left, { bottom_right.x, top_left.y }, contact)) {
        points.push_back(contact);
        contact_edge_point_A = top_left;
        contact_edge_point_B = { bottom_right.x, top_left.y };
    }
    if (Line_Line(lineA, lineB, bottom_right, { top_left.x, bottom_right.y }, contact)) {
        points.push_back(contact);
        contact_edge_point_A = bottom_right;
        contact_edge_point_B = { top_left.x, bottom_right.y };
    }
    if (Line_Line(lineA, lineB, bottom_right, { bottom_right.x, top_left.y }, contact)) {
        points.push_back(contact);
        contact_edge_point_A = { bottom_right.x, top_left.y };
        contact_edge_point_B = bottom_right;
    }
    if (points.empty()) {
        return;
    }

    Vector2 norm_perp;
    float norm_dist{ 0 };
    Vector2 rect_center = aabb->GetCenter() - lineA;

    if (points.size() == 1) {
        contact = points[0];
        Vector2 endLine = lineA;
        if ((lineB - contact).LengthSquared() < (lineA - contact).LengthSquared()) {
            endLine = lineB;
        }
        Vector2 contactCenter = (endLine + contact) / 2;

        Vector2 pointOnRect;
        if (contactCenter.x - aabb->GetCenter().x < 0) {
            pointOnRect.x = top_left.x;
        }
        else {
            pointOnRect.x = bottom_right.x;
        }
        if (contactCenter.y - aabb->GetCenter().y < 0) {
            pointOnRect.y = top_left.y;
        }
        else {
            pointOnRect.y = bottom_right.y;
        }
        Vector2 selectedPoint;
        if (std::abs(pointOnRect.x - contactCenter.x) < std::abs(pointOnRect.y - contactCenter.y)) {
            if (std::abs(endLine.x - pointOnRect.x) < std::abs(contact.x - pointOnRect.x))
            {
                pointOnRect.y = contact.y;
                selectedPoint.y = contact.y;
                selectedPoint.x = contact.x;
            }
            else
            {
                pointOnRect.y = endLine.y;
                selectedPoint.y = endLine.y;
                selectedPoint.x = endLine.x;
            }
        }
        else {
            if (std::abs(endLine.y - pointOnRect.y) < std::abs(contact.y - pointOnRect.y))
            {
                pointOnRect.x = contact.x;
                selectedPoint.x = contact.x;
                selectedPoint.y = contact.y;
            }
            else
            {
                pointOnRect.x = endLine.x;
                selectedPoint.x = endLine.x;
                selectedPoint.y = endLine.y;
            }
        }

        ciA.contactPoints.emplace_back(pointOnRect);
        ciA.contactPoints.emplace_back(selectedPoint);

        norm_perp = pointOnRect - selectedPoint;
        norm_dist = norm_perp.Length();
        if (norm_dist > 1e-10) {
            norm_perp = norm_perp.Normalize();
        }

    }
    else if (points.size() == 2) {
        Vector2 perpendicular = (lineB - lineA).Perpendicular();
        Vector2 rect_points[4] = { top_left, {bottom_right.x, top_left.y}, bottom_right, {top_left.x, bottom_right.y} };

        for (int i = 0; i < 4; i++)
        {
            rect_points[i] -= lineA;
        }
        int sign = std::signbit(rect_center.DotProduct(perpendicular)) ? 1 : -1;
        int far_point_n{ 0 };
        float far_dist{ 0 };
        for (int i = 0; i < 4; i++)
        {
            float project = rect_points[i].DotProduct(perpendicular);
            if (std::signbit(sign) == std::signbit(project)) {
                if (std::abs(project) >= std::abs(far_dist)) {
                    far_dist = project;
                    far_point_n = i;
                }
            }
        }
        contact = (points[0] + points[1]) / 2;
        norm_perp = perpendicular.Normalize();
        norm_dist = far_dist / perpendicular.Length();
    }

    ciA.thisCollider = line;
    ciA.otherCollider = aabb;
    ciA.normal = norm_perp;
    ciA.depth = norm_dist;

    ciB.thisCollider = aabb;
    ciB.otherCollider = line;
    ciB.normal = -norm_perp;
    ciB.depth = norm_dist;

    Collider::collisionQueue.push({ ciA, ciB });
}

// ok
void findCollision(std::shared_ptr<Line> line, std::shared_ptr<Circle> circle)
{
    const Vector2 linePointA = line->GetPointA();
    const Vector2 linePointB = line->GetPointB();
    const Vector2 circleCenter = circle->GetCenter();
    const float circleRadius = circle->GetRadius();

    Vector2 dir = linePointB - linePointA;
    Vector2 v = circleCenter - linePointA;

    float t = std::clamp(v.DotProduct(dir) / dir.LengthSquared(), 0.f, 1.f);

    Vector2 closest_point = linePointA + dir * t;

    Vector2 diff = closest_point - circleCenter;
    if (diff.LengthSquared() > circleRadius * circleRadius) return; // если ближайшая точка вне круга 

    float len = (closest_point - circleCenter).Length();
    Vector2 norm = (closest_point - circleCenter) / len;

    CollisionInfoForCollider ciA, ciB;

    ciA.thisCollider = line;
    ciA.otherCollider = circle;
    ciA.normal = norm;
    ciA.depth = circleRadius - len;

    ciB.thisCollider = circle;
    ciB.otherCollider = line;
    ciB.normal = -norm;
    ciB.depth = circleRadius - len;

    Collider::collisionQueue.push({ ciA, ciB });
}

// Сделать
void findCollision(std::shared_ptr<Line> line, std::shared_ptr<Capsule> caps) {
    Vector2 center1 = caps->GetCircleACenter();
    Vector2 center2 = caps->GetCircleBCenter();
    float r1 = caps->GetRadius();

    Vector2 top_left1 = caps->GetAABBTopLeft();
    Vector2 bottom_right1 = caps->GetAABBBottomRight();

    Vector2 line_a = line->GetPointA();
    Vector2 line_b = line->GetPointB();

    //CollisionInfo info3 = Line_AABB_collision(line_a, line_b, top_left1, bottom_right1);
    //if (info3.intersection) {
    //    ci.contactPoints.push_back(info3.pointA);
    //    ci.contactPoints.push_back(info3.pointB);
    //    ci.intersection = true;
    //}
    //CollisionInfo info1 = Line_Circle_Collision(line_a, line_b, center1, r1);
    //if (info1.intersection) {
    //    ci.contactPoints.push_back(info1.pointA);
    //    ci.contactPoints.push_back(info1.pointB);
    //    ci.intersection = true;
    //}
    //CollisionInfo info2 = Line_Circle_Collision(line_a, line_b, center2, r1);
    //if (info2.intersection) {
    //    ci.contactPoints.push_back(info2.pointA);
    //    ci.contactPoints.push_back(info2.pointB);
    //    ci.intersection = true;
    //}
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////

// ok
void findCollision(std::shared_ptr<AABB> aabb1, std::shared_ptr<AABB> aabb2) {
    // Получаем центры обоих AABB и их половинные размеры
    const Vector2 center1 = aabb1->GetCenter();
    const Vector2 center2 = aabb2->GetCenter();

    // Половинная ширина и половинная высота для первого AABB
    const float halfWidth1 = aabb1->size.x * 0.5f;
    const float halfHeight1 = aabb1->size.y * 0.5f;

    // Половинная ширина и половинная высота для второго AABB
    const float halfWidth2 = aabb2->size.x * 0.5f;
    const float halfHeight2 = aabb2->size.y * 0.5f;

    // Вектор смещения между центрами
    Vector2 delta = center2 - center1;

    // Абсолютные величины смещения
    float absDeltaX = std::abs(delta.x);
    float absDeltaY = std::abs(delta.y);

    // Вычисляем перекрытие по осям
    float overlapX = (halfWidth1 + halfWidth2) - absDeltaX;
    float overlapY = (halfHeight1 + halfHeight2) - absDeltaY;

    // Если нет перекрытия по одной из осей, значит коллизии нет
    if (overlapX <= 0.0f || overlapY <= 0.0f) {
        return;
    }

    // Определим нормаль и глубину проникновения
    Vector2 collisionNormal{ 0.0f, 0.0f };
    float penetrationDepth = 0.0f;

    if (overlapX < overlapY) {
        // Коллизия по оси X (меньшее перекрытие)
        penetrationDepth = overlapX;
        // Нормаль по направлению вдоль X (знак зависит от delta.x)
        collisionNormal.x = (delta.x < 0.0f) ? -1.0f : 1.0f;
        collisionNormal.y = 0.0f;
    }
    else {
        // Коллизия по оси Y (меньшее или равное перекрытие)
        penetrationDepth = overlapY;
        // Нормаль по направлению вдоль Y (знак зависит от delta.y)
        collisionNormal.x = 0.0f;
        collisionNormal.y = (delta.y < 0.0f) ? -1.0f : 1.0f;
    }

    // Создаём объекты CollisionInfoForCollider для каждого AABB
    CollisionInfoForCollider ciA;
    ciA.thisCollider = aabb1;
    ciA.otherCollider = aabb2;
    ciA.normal = -collisionNormal;
    ciA.depth = penetrationDepth;

    CollisionInfoForCollider ciB;
    ciB.thisCollider = aabb2;
    ciB.otherCollider = aabb1;
    ciB.normal = collisionNormal;
    ciB.depth = penetrationDepth;

    // Помещаем пару в очередь коллизий
    Collider::collisionQueue.push({ ciA, ciB });
}

// ok
void findCollision(std::shared_ptr<AABB> aabb, std::shared_ptr<Circle> circle) {
    // Находим центр прямоугольника на основе его верхней левой и нижней правой точки
    const Vector2 aabbPos = aabb->GetTopLeft();
    const Vector2 aabbCenter = aabb->GetCenter();
    const Vector2 aabb_bottom_right = aabb->GetBottomRight();
    const Vector2 circleCenter = circle->GetCenter();
    const float r = circle->GetRadius();

    Vector2 closest =
    {
        std::clamp(circleCenter.x, aabbPos.x, aabb_bottom_right.x),
        std::clamp(circleCenter.y, aabbPos.y, aabb_bottom_right.y)
    };

    if ((circleCenter - closest).LengthSquared() > r * r) return;

    CollisionInfoForCollider ciA, ciB;
    ciA.thisCollider = aabb;
    ciA.otherCollider = circle;

    ciB.thisCollider = circle;
    ciB.otherCollider = aabb;

    float len{ 0 };
    Vector2 dir;

    if (closest == circleCenter) {
        Vector2 pos_on_aabb = circleCenter - aabbCenter;
        Vector2 k(aabb->size.x / 2 / std::abs(pos_on_aabb.x), aabb->size.y / 2 / std::abs(pos_on_aabb.y));

        if (k.x > k.y)
        {
            pos_on_aabb *= k.y;
        }
        else {
            pos_on_aabb *= k.x;
        }

        Vector2 dir = aabbCenter + pos_on_aabb - circleCenter + (circleCenter - aabbCenter).SetNormalize() * r;
        float depth = dir.Length();
        dir /= depth;

        ciA.normal = -dir;
        ciA.depth = depth;

        ciB.normal = dir;
        ciB.depth = depth;
    }
    else {
        len = (closest - circleCenter).Length();
        dir = (closest - circleCenter) / len;
        len = r - len;

        ciA.normal = dir;
        ciA.depth = len;

        ciB.normal = -dir;
        ciB.depth = len;
    }

    Collider::collisionQueue.push({ ciA, ciB });
}

// ok
void findCollision(std::shared_ptr<AABB> aabb, std::shared_ptr<Capsule> capsule) {
    // 1. Получаем границы AABB и данные по капсуле
    const Vector2 aabbMin = aabb->GetTopLeft();
    const Vector2 aabbMax = aabb->GetBottomRight();

    const Vector2 capsuleCircleA = capsule->GetCircleACenter();
    const Vector2 capsuleCircleB = capsule->GetCircleBCenter();
    const float capsuleRadius = capsule->GetRadius();

    // 2. Находим ближайшую точку на AABB к центру CircleA капсулы
    Vector2 closestOnAABB = {
        std::clamp(capsuleCircleA.x, aabbMin.x, aabbMax.x),
        std::clamp(capsuleCircleA.y, aabbMin.y, aabbMax.y)
    };

    // 3. Вычисляем вектор сегмента капсулы
    Vector2 capsuleSegment = capsuleCircleB - capsuleCircleA;
    float segmentLength = capsuleSegment.Length();

    // 3a. Если сегмент вырожден (две окружности совпадают) — сводим к проверке Circle vs AABB
    if (segmentLength == 0.0f) {
        // Проверяем расстояние от центра круга (CircleA) до прямоугольника
        Vector2 diff = closestOnAABB - capsuleCircleA;
        float distSq = diff.LengthSquared();

        if (distSq > capsuleRadius * capsuleRadius) {
            return;  // столкновения нет
        }

        float distance = std::sqrt(distSq);
        float penetrationDepth = capsuleRadius - distance;
        Vector2 penetrationNorm;

        if (distance == 0.0f) {
            // Точка точно совпадает с центром круга — задаём любую нормаль
            penetrationNorm = Vector2(1.0f, 0.0f);
        }
        else {
            penetrationNorm = diff / distance;  // нормализуем вектор diff
        }

        // Заполняем структуру для AABB
        CollisionInfoForCollider ciA;
        ciA.thisCollider = aabb;
        ciA.otherCollider = capsule;
        ciA.normal = penetrationNorm;  // нормаль от AABB к кругу
        ciA.depth = penetrationDepth;

        // Заполняем структуру для Capsule (круга)
        CollisionInfoForCollider ciB;
        ciB.thisCollider = capsule;
        ciB.otherCollider = aabb;
        ciB.normal = -penetrationNorm;   // нормаль от круга к AABB
        ciB.depth = penetrationDepth;

        Collider::collisionQueue.push({ ciA, ciB });
        return;
    }

    // 4. Нормализуем направление сегмента капсулы
    Vector2 segmentDir = capsuleSegment / segmentLength;

    // 5. Проецируем точку closestOnAABB на сегмент (отрезок) капсулы
    float t = (closestOnAABB - capsuleCircleA).DotProduct(segmentDir);
    t = std::clamp(t, 0.0f, segmentLength);
    Vector2 closestOnAxis = capsuleCircleA + segmentDir * t;

    // 6. Вычисляем вектор от точки на оси капсулы к точке на AABB (без учёта радиуса)
    Vector2 collisionVec = closestOnAABB - closestOnAxis;
    float distSq = collisionVec.LengthSquared();

    // 7. Если расстояние больше радиуса — нет столкновения
    if (distSq > capsuleRadius * capsuleRadius) {
        return;
    }

    // 8. Есть пересечение: вычисляем глубину проникновения и нормаль
    float distance = std::sqrt(distSq);
    float penetrationDepth = capsuleRadius - distance;
    Vector2 penetrationNorm;

    if (distance == 0.0f) {
        // Случай точного совпадения точки на AABB и точки на оси капсулы
        penetrationNorm = Vector2(1.0f, 0.0f);
    }
    else {
        penetrationNorm = collisionVec / distance;  // нормализуем
    }

    // 9. Заполняем CollisionInfo для AABB
    CollisionInfoForCollider ciA;
    ciA.thisCollider = aabb;
    ciA.otherCollider = capsule;
    ciA.normal = penetrationNorm;  // нормаль от AABB к капсуле
    ciA.depth = penetrationDepth;

    // 10. Заполняем CollisionInfo для Capsule
    CollisionInfoForCollider ciB;
    ciB.thisCollider = capsule;
    ciB.otherCollider = aabb;
    ciB.normal = -penetrationNorm;   // нормаль от капсулы к AABB
    ciB.depth = penetrationDepth;

    // 11. Добавляем в очередь столкновений
    Collider::collisionQueue.push({ ciA, ciB });
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////

// ok
void findCollision(std::shared_ptr<Circle> circle1, std::shared_ptr<Circle> circle2) {
    // Вычисляем квадрат евклидова расстояния между центрами
    const Vector2 circleCenter1 = circle1->GetCenter();
    const Vector2 circleCenter2 = circle2->GetCenter();

    float dist_squared = (circleCenter1 - circleCenter2).LengthSquared();
    float radius_sum = circle1->radius + circle2->radius;

    // Проверяем условие столкновения (сравнение квадратов для оптимизации)
    if (dist_squared < radius_sum * radius_sum) {
        // Определяем направление от центра первой окружности ко второй окружности
        Vector2 direction = circleCenter2 - circleCenter1;
        float depth = direction.Length();
        direction /= depth;
        depth = circle1->radius + circle2->radius - depth;

        //// Находим точку на окружности 1, ближайшую к центру окружности 2
        //Vector2 point1 = circleCenter1 + direction * circle1->radius;
        //
        //// Находим точку на окружности 2, ближайшую к центру окружности 1
        //Vector2 point2 = circleCenter2 - direction * circle2->radius;

        CollisionInfoForCollider ciA, ciB;
        ciA.thisCollider = circle1;
        ciA.otherCollider = circle2;

        ciB.thisCollider = circle2;
        ciB.otherCollider = circle1;

        ciA.normal = -direction;
        ciA.depth = depth;

        ciB.normal = direction;
        ciB.depth = depth;

        Collider::collisionQueue.push({ ciA, ciB });
    }
};

// wip
void findCollision(std::shared_ptr<Circle> circle, std::shared_ptr<Capsule> capsule) {
    // Центры и радиусы
    const Vector2 circleCenter = circle->GetCenter();
    const Vector2 capsuleCircleA = capsule->GetCircleACenter();
    const Vector2 capsuleCircleB = capsule->GetCircleBCenter();
    const float capsuleRadius = capsule->GetRadius();
    const float circleRadius = circle->GetRadius();

    // 1. Проверка расстояния до концов капсулы (окружности A и B)
    Vector2 closestPointOnCapsule = capsuleCircleA;
    float minDistanceSquared = (circleCenter - capsuleCircleA).LengthSquared();

    const float distanceToB = (circleCenter - capsuleCircleB).LengthSquared();

    if (distanceToB < minDistanceSquared) {
        closestPointOnCapsule = capsuleCircleB;
        minDistanceSquared = distanceToB;
    }

    // 2. Проверка расстояния до центрального сегмента капсулы
    Vector2 capsuleSegment = capsuleCircleB - capsuleCircleA;
    const float segmentLength = capsuleSegment.Length();
    Vector2 segmentDirection = capsuleSegment.SetNormalize();

    // Проецируем центр окружности на сегмент капсулы
    float projection = (circleCenter - capsuleCircleA).DotProduct(segmentDirection);

    // Ограничиваем проекцию в пределах длины сегмента
    if (projection < 0) {
        projection = 0;  // Ближе к кругу A
    }
    else if (projection > segmentLength) {
        projection = segmentLength;  // Ближе к кругу B
    }

    // Точка на сегменте (линии) капсулы
    const Vector2 pointOnSegment = capsuleCircleA + segmentDirection * projection;

    // Проверяем расстояние от центра окружности до этой точки
    const float distanceToSegmentSquared = (circleCenter - pointOnSegment).LengthSquared();
    if (distanceToSegmentSquared < minDistanceSquared) {
        closestPointOnCapsule = pointOnSegment;
        minDistanceSquared = distanceToSegmentSquared;
    }

    // 3. Проверка пересечения
    const float combinedRadii = circleRadius + capsuleRadius;

    // 4. Вычисляем точки столкновения
    Vector2 collisionNormal = circleCenter - closestPointOnCapsule;
    if (collisionNormal.LengthSquared() > 0) {
        collisionNormal.SetNormalize();
    }

    // `point1` — точка на окружности
    const Vector2 point1 = circleCenter - collisionNormal * circleRadius;

    // `point2` — точка на границе капсулы (учитываем радиус капсулы)
    const Vector2 point2 = closestPointOnCapsule + collisionNormal * capsuleRadius;

    // Возвращаем информацию о пересечении
    return;// CollisionInfo(point1, point2, minDistanceSquared <= combinedRadii * combinedRadii);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////

// wip
void findCollision(std::shared_ptr<Capsule> capsule1, std::shared_ptr<Capsule> capsule2) {
    // Получаем данные первой капсулы
    const Vector2 capsule1CircleA = capsule1->GetCircleACenter();
    const Vector2 capsule1CircleB = capsule1->GetCircleBCenter();
    const float capsule1Radius = capsule1->GetRadius();

    // Получаем данные второй капсулы
    const Vector2 capsule2CircleA = capsule2->GetCircleACenter();
    const Vector2 capsule2CircleB = capsule2->GetCircleBCenter();
    const float capsule2Radius = capsule2->GetRadius();

    // Минимальное расстояние для пересечения (радиус1 + радиус2)
    const float combinedRadius = capsule1Radius + capsule2Radius;

    // Сегмент первой капсулы
    const Vector2 segment1 = capsule1CircleB - capsule1CircleA;
    const float segment1Length = segment1.Length();

    // Сегмент второй капсулы
    const Vector2 segment2 = capsule2CircleB - capsule2CircleA;
    const float segment2Length = segment2.Length();

    // Проверяем, что сегменты не нулевые
    const Vector2 direction1 = segment1Length > 0.0f ? segment1 / segment1Length : Vector2(0, 0);
    const Vector2 direction2 = segment2Length > 0.0f ? segment2 / segment2Length : Vector2(0, 0);

    // Находим ближайшие точки на сегментах с использованием проекций
    const float t1 = std::clamp((capsule2CircleA - capsule1CircleA).DotProduct(direction1) / segment1Length, 0.0f, 1.0f);
    const float t2 = std::clamp((capsule1CircleA - capsule2CircleA).DotProduct(direction2) / segment2Length, 0.0f, 1.0f);

    const Vector2 point1 = capsule1CircleA + direction1 * t1 * segment1Length,
        point2 = capsule2CircleA + direction2 * t2 * segment2Length;

    // Вычисляем вектор между ближайшими точками
    Vector2 collisionVector = point2 - point1;

    // Проверяем пересечение
    if (collisionVector.LengthSquared() <= combinedRadius * combinedRadius) {
        const Vector2 collisionNormal = collisionVector.SetNormalize();
        const Vector2 point1OnBoundary = point1 + collisionNormal * capsule1Radius;
        const Vector2 point2OnBoundary = point2 - collisionNormal * capsule2Radius;
        return;// CollisionInfo(point1OnBoundary, point2OnBoundary, true);
    }
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////

// ok
void findCollision(std::shared_ptr<ConvexHull> hallA, std::shared_ptr<ConvexHull> hallB)
{    
    // Получаем мировые вершины
    const std::vector<Vector2> vertsA = hallA->GetVertices();
    const std::vector<Vector2> vertsB = hallB->GetVertices();

    float minOverlap = FLT_MAX;       // минимальная глубина проникновения
    Vector2 bestAxis(0.0f, 0.0f);     // ось, по которой глубина минимальна

    // Центры масс (просто для ориентации направления нормали)
    Vector2 centerA(0.0f, 0.0f);
    for (const auto& v : vertsA) centerA += v;
    centerA /= static_cast<float>(vertsA.size());

    Vector2 centerB(0.0f, 0.0f);
    for (const auto& v : vertsB) centerB += v;
    centerB /= static_cast<float>(vertsB.size());

    // Лямбда для обработки каждой грани обоих многоугольников
    auto testEdgesForCollision = [&](const std::vector<Vector2>& verts1, const std::vector<Vector2>& verts2) {
        size_t count1 = verts1.size();
        for (size_t i = 0; i < count1; ++i)
        {
            Vector2 p1 = verts1[i];
            Vector2 p2 = verts1[(i + 1) % count1];
            Vector2 edge = p2 - p1;

            // Нормализуем нормаль к этому ребру
            Vector2 axis(-edge.y, edge.x);
            float axisLen = axis.Length();
            if (axisLen == 0.0f) continue; // на всякий случай
            axis /= axisLen;

            // Проекция A
            float minA = FLT_MAX;
            float maxA = -FLT_MAX;
            for (const auto& v : verts1)
            {
                float proj = v.DotProduct(axis);
                minA = std::min(minA, proj);
                maxA = std::max(maxA, proj);
            }

            // Проекция B
            float minB = FLT_MAX;
            float maxB = -FLT_MAX;
            for (const auto& v : verts2)
            {
                float proj = v.DotProduct(axis);
                minB = std::min(minB, proj);
                maxB = std::max(maxB, proj);
            }

            // Если интервалы не перекрываются – выходим без столкновения
            if (maxA < minB || maxB < minA)
            {
                return false; // значит, столкновения нет
            }

            // Иначе вычисляем глубину перекрытия по этой оси
            float overlap = std::min(maxA, maxB) - std::max(minA, minB);
            if (overlap < minOverlap)
            {
                minOverlap = overlap;
                bestAxis = axis;

                // Направление нормали: от полигона A к полигону B
                if ((centerB - centerA).DotProduct(bestAxis) < 0.0f)
                {
                    bestAxis = bestAxis * -1.0f;
                }
            }
        }
        return true;
        };

    // Проверяем оси от полигона A и B
    // Разделяющая ось найдена, значит, коллизии нет – просто выходим
    if (!testEdgesForCollision(vertsA, vertsB)) return;
    if (!testEdgesForCollision(vertsB, vertsA)) return;

    // Если мы сюда дошли, значит, пересечений по всем осям нет, т.е. есть врезание
    // И minOverlap и bestAxis уже установлены

    // Формируем два объекта CollisionInfoForCollider и пушим в очередь
    CollisionInfoForCollider ciA, ciB;
    ciA.thisCollider = hallA;
    ciA.otherCollider = hallB;
    ciA.normal = -bestAxis;      // нормаль от A к B
    ciA.depth = minOverlap;     // глубина проникновения

    ciB.thisCollider = hallB;
    ciB.otherCollider = hallA;
    ciB.normal = bestAxis; // обратная нормаль
    ciB.depth = minOverlap;

    Collider::collisionQueue.push({ ciA, ciB });
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////



///////////////////////////////////////////////////////////////////////////////////////////////////////////////

void FindCollision(size_t hash1, std::shared_ptr<Collider> coll1, size_t hash2, std::shared_ptr<Collider> coll2) {

    //if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Point>(), GetHashCode<Line>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        findCollision(std::dynamic_pointer_cast<Point>(coll1), std::dynamic_pointer_cast<Line>(coll2));
    //    })) return;
    
    //if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Point>(), GetHashCode<AABB>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        findCollision(std::dynamic_pointer_cast<Point>(coll1), std::dynamic_pointer_cast<AABB>(coll2));
    //    })) return;
    
    //if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Point>(), GetHashCode<Circle>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        findCollision(std::dynamic_pointer_cast<Point>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
    //    })) return;
    
    //if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Point>(), GetHashCode<Capsule>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        findCollision(std::dynamic_pointer_cast<Point>(coll1), std::dynamic_pointer_cast<Capsule>(coll2));
    //    })) return ;
    
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    
    //if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Line>(), GetHashCode<Line>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        findCollision(std::dynamic_pointer_cast<Line>(coll1), std::dynamic_pointer_cast<Line>(coll2));
    //    })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Line>(), GetHashCode<AABB>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            findCollision(std::dynamic_pointer_cast<Line>(coll1), std::dynamic_pointer_cast<AABB>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Line>(), GetHashCode<Circle>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            findCollision(std::dynamic_pointer_cast<Line>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return;

    //if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Line>(), GetHashCode<Capsule>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        findCollision(std::dynamic_pointer_cast<Line>(coll1), std::dynamic_pointer_cast<Capsule>(coll2));
    //    })) return;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    
    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<AABB>(), GetHashCode<AABB>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            findCollision(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<AABB>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<AABB>(), GetHashCode<Circle>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            findCollision(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return;
    
    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<AABB>(), GetHashCode<Capsule>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            findCollision(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<Capsule>(coll2));
        })) return;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Circle>(), GetHashCode<Circle>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            findCollision(std::dynamic_pointer_cast<Circle>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return;

    //if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Circle>(), GetHashCode<Capsule>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        findCollision(std::dynamic_pointer_cast<Circle>(coll1), std::dynamic_pointer_cast<Capsule>(coll2));
    //    })) return;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////
    
    //if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Capsule>(), GetHashCode<Capsule>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        findCollision(std::dynamic_pointer_cast<Capsule>(coll1), std::dynamic_pointer_cast<Capsule>(coll2));
    //    })) return;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<ConvexHull>(), GetHashCode<ConvexHull>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            if (std::dynamic_pointer_cast<ConvexHull>(coll1)->GetVerticesSize() + 
                std::dynamic_pointer_cast<ConvexHull>(coll2)->GetVerticesSize() <= 20)
                findCollision(std::dynamic_pointer_cast<ConvexHull>(coll1), std::dynamic_pointer_cast<ConvexHull>(coll2));
            findCollisionGJK(coll1, SupportConvexHull, coll2, SupportConvexHull);
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<ConvexHull>(), GetHashCode<Point>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            findCollisionGJK(coll1, SupportConvexHull, coll2, SupportPoint);
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<ConvexHull>(), GetHashCode<Line>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            findCollisionGJK(coll1, SupportConvexHull, coll2, SupportLine);
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<ConvexHull>(), GetHashCode<AABB>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            findCollisionGJK(coll1, SupportConvexHull, coll2, SupportAABB);
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<ConvexHull>(), GetHashCode<Circle>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            findCollisionGJK(coll1, SupportConvexHull, coll2, SupportCircle);
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<ConvexHull>(), GetHashCode<Capsule>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            findCollisionGJK(coll1, SupportConvexHull, coll2, SupportCapsule);
        })) return;

}


void IsIntersection(size_t hash1, std::shared_ptr<Collider> coll1, size_t hash2, std::shared_ptr<Collider> coll2) 
{

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Point>(), GetHashCode<AABB>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<Point>(coll2), std::dynamic_pointer_cast<AABB>(coll1));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Point>(), GetHashCode<Circle>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<Point>(coll2), std::dynamic_pointer_cast<Circle>(coll1));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Point>(), GetHashCode<Capsule>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<Point>(coll2), std::dynamic_pointer_cast<Capsule>(coll1));
        })) return;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Line>(), GetHashCode<AABB>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<Line>(coll2), std::dynamic_pointer_cast<AABB>(coll1));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Line>(), GetHashCode<Circle>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<Line>(coll2), std::dynamic_pointer_cast<Circle>(coll1));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Line>(), GetHashCode<Capsule>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<Line>(coll2), std::dynamic_pointer_cast<Capsule>(coll1));
        })) return;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<AABB>(), GetHashCode<AABB>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<AABB>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<AABB>(), GetHashCode<Circle>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<AABB>(), GetHashCode<Capsule>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<AABB>(coll2), std::dynamic_pointer_cast<Capsule>(coll1));
        })) return;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Circle>(), GetHashCode<Circle>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<Circle>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Circle>(), GetHashCode<Capsule>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<Circle>(coll2), std::dynamic_pointer_cast<Capsule>(coll1));
        })) return;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////


    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Capsule>(), GetHashCode<Capsule>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<Capsule>(coll1), std::dynamic_pointer_cast<Capsule>(coll2));
        })) return;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<ConvexHull>(), GetHashCode<ConvexHull>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<ConvexHull>(coll1), std::dynamic_pointer_cast<ConvexHull>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<ConvexHull>(), GetHashCode<Point>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<ConvexHull>(coll1), std::dynamic_pointer_cast<Point>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<ConvexHull>(), GetHashCode<Line>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<ConvexHull>(coll1), std::dynamic_pointer_cast<Line>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<ConvexHull>(), GetHashCode<AABB>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<ConvexHull>(coll1), std::dynamic_pointer_cast<AABB>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<ConvexHull>(), GetHashCode<Circle>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<ConvexHull>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<ConvexHull>(), GetHashCode<Capsule>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<ConvexHull>(coll1), std::dynamic_pointer_cast<Capsule>(coll2));
        })) return;
}