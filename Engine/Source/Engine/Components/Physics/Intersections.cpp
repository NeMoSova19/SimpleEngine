#include <Engine/Components/Physics/Intersections.hpp>
#include <Engine/Components/Physics/AABB.hpp>
#include <Engine/Components/Physics/Circle.hpp>
#include <Engine/Components/Physics/Capsule.hpp>
#include <Engine/Components/Physics/Line.hpp>
#include <Engine/Components/Physics/Point.hpp>
#include <Engine/Components/Physics/Polygon.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Core/GameObject.hpp>
#include <numbers>
#include <source_location>
#include <Engine/Debug/PerformanceProfiler.hpp>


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


inline bool Line_Line(Vector2 const& line1A, Vector2 const& line1B, Vector2 const& line2A, Vector2 const& line2B, Vector2& contact)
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

    contact = point;

    return (i >= 0 && i <= 1.f && j >= 0 && j <= 1.f);
}


// ok
inline bool Circle_Point(Vector2 const& pos1, float r1, Vector2 const& point) {
    return (point - pos1).LengthSquared() <= r1 * r1;
}

// ok
inline bool AABB_Point(Vector2 const& top_left, Vector2 const& bottom_right, Vector2 const& point) {
    return
        point.x >= top_left.x && point.x <= bottom_right.x
        &&
        point.y >= top_left.y && point.y <= bottom_right.y;
}

// ok
inline bool Capsule_Point(Vector2 const& circleA, Vector2 const& circleB, float r, Vector2 const& point) {
    if (Circle_Point(circleA, r, point)) return true;
    if (Circle_Point(circleB, r, point)) return true;
    if (circleA.x == circleB.x) // vertical
    {
        if (AABB_Point(circleA + Vector2(-r, 0), circleB + Vector2(r, 0), point)) return true;
    }
    else
    {
        if (AABB_Point(circleA + Vector2(0, -r), circleB + Vector2(0, r), point)) return true;
    }
    return false;
}


// ok
inline bool Circle_Line(Vector2 const& pos1, float r1, Vector2 const& lineA, Vector2 const& lineB) {
    Vector2 dir = lineB - lineA;
    Vector2 v = pos1 - lineA;

    float t = std::clamp(v.DotProduct(dir) / dir.LengthSquared(), 0.f, 1.f);

    Vector2 closest_point = lineA + dir * t;

    Vector2 diff = closest_point - pos1;
    return diff.LengthSquared() <= r1 * r1;
}


// ok
inline bool AABB_Line(Vector2 const& top_left, Vector2 const& bottom_right, Vector2 const& lineA, Vector2 const& lineB) {
    if (Line_Line(lineA, lineB, top_left,     { top_left.x, bottom_right.y })) return true;
    if (Line_Line(lineA, lineB, top_left,     { bottom_right.x, top_left.y })) return true;
    if (Line_Line(lineA, lineB, bottom_right, { top_left.x, bottom_right.y })) return true;
    if (Line_Line(lineA, lineB, bottom_right, { bottom_right.x, top_left.y })) return true;
    return false;
}

// ok
inline bool Circle_Circle(Vector2 const& pos1, Vector2 const& pos2, float r1, float r2) {
    return (pos2 - pos1).LengthSquared() <= std::powf(r1 + r2, 2.f);
}

inline bool AABB_AABB(Vector2 const& top_left1, Vector2 const& bottom_right1, Vector2 const& top_left2, Vector2 const& bottom_right2) {
    return
        bottom_right1.x >= top_left2.x && top_left1.x <= bottom_right2.x
        &&
        bottom_right1.y >= top_left2.y && top_left1.y <= bottom_right2.y;
}

inline bool AABB_Circle(Vector2 const& top_left, Vector2 const& bottom_right, Vector2 const& center, float r) {
    Vector2 closest = 
    { 
        std::clamp(center.x, top_left.x, bottom_right.x),
        std::clamp(center.y, top_left.y, bottom_right.y)
    };

    return (center - closest).LengthSquared() <= r * r;
}


// Функция пересечения SAT (WIP)
static bool Polygon_Polygon(const std::vector<Vector2>& vertsA, const std::vector<Vector2>& vertsB)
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




// Capsule - Circle
void isIntersection(std::shared_ptr<Capsule> caps, std::shared_ptr<Circle> c) {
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

// Capsule - AABB
void isIntersection(std::shared_ptr<Capsule> caps, std::shared_ptr<AABB> aabb) {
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

// Capsule - Line
void isIntersection(std::shared_ptr<Capsule> caps, std::shared_ptr<Line> line) {
    Vector2 center1 = caps->GetCircleACenter();
    Vector2 center2 = caps->GetCircleBCenter();
    float r1 = caps->GetRadius();
    Vector2 top_left1 = caps->GetAABBTopLeft();
    Vector2 bottom_right1 = caps->GetAABBBottomRight();
    Vector2 line_a = line->GetPointA();
    Vector2 line_b = line->GetPointB();

    if (Circle_Line(center1, r1, line_a, line_b)) {
        Collider::triggerQueue.emplace(caps, line);
        Collider::triggerQueue.emplace(line, caps);
        return;
    }
    if (Circle_Line(center2, r1, line_a, line_b)) {
        Collider::triggerQueue.emplace(caps, line);
        Collider::triggerQueue.emplace(line, caps);
        return;
    }
    if (AABB_Line(top_left1, bottom_right1, line_a, line_b)) {
        Collider::triggerQueue.emplace(caps, line);
        Collider::triggerQueue.emplace(line, caps);
        return;
    }
}

// Capsule - Point
void isIntersection(std::shared_ptr<Capsule> c, std::shared_ptr<Point> p) {
    if (!Capsule_Point(c->GetCircleACenter(), c->GetCircleBCenter(), c->GetRadius(), p->GetPosition())) return;
    Collider::triggerQueue.emplace(c, p);
    Collider::triggerQueue.emplace(p, c);
}


// AABB - AABB
void isIntersection(std::shared_ptr<AABB> aabb1, std::shared_ptr<AABB> aabb2) {
    if (!AABB_AABB(aabb1->GetTopLeft(), aabb1->GetBottomRight(), aabb2->GetTopLeft(), aabb2->GetBottomRight())) return;
    Collider::triggerQueue.emplace(aabb1, aabb2);
    Collider::triggerQueue.emplace(aabb2, aabb1);
}

// AABB - Circle
void isIntersection(std::shared_ptr<AABB> aabb, std::shared_ptr<Circle> c) {
    if (!AABB_Circle(aabb->GetTopLeft(), aabb->GetBottomRight(), c->GetCenter(), c->GetRadius())) return;
    Collider::triggerQueue.emplace(aabb, c);
    Collider::triggerQueue.emplace(c, aabb);
}

// AABB - Line
void isIntersection(std::shared_ptr<AABB> aabb, std::shared_ptr<Line> line) {
    if (!AABB_Line(aabb->GetTopLeft(), aabb->GetBottomRight(), line->GetPointA(), line->GetPointB())) return;
    Collider::triggerQueue.emplace(aabb, line);
    Collider::triggerQueue.emplace(line, aabb);
}

// AABB - Point
void isIntersection(std::shared_ptr<AABB> aabb, std::shared_ptr<Point> p) {
    if (!AABB_Point(aabb->GetTopLeft(), aabb->GetBottomRight(), p->GetPosition())) return;
    Collider::triggerQueue.emplace(aabb, p);
    Collider::triggerQueue.emplace(p, aabb);
}


// Circle - Circle
void isIntersection(std::shared_ptr<Circle> c1, std::shared_ptr<Circle> c2) {
    if (!Circle_Circle(c1->GetCenter(), c2->GetCenter(), c1->GetRadius(), c2->GetRadius())) return;
    Collider::triggerQueue.emplace(c1, c2);
    Collider::triggerQueue.emplace(c2, c1);
}

// Circle - Line
void isIntersection(std::shared_ptr<Circle> c1, std::shared_ptr<Line> line) {
    if (!Circle_Line(c1->GetCenter(), c1->GetRadius(), line->GetPointA(), line->GetPointB())) return;
    Collider::triggerQueue.emplace(c1, line);
    Collider::triggerQueue.emplace(line, c1);
}

// Circle - Point
void isIntersection(std::shared_ptr<Circle> c, std::shared_ptr<Point> p) {
    if (!Circle_Point(c->GetCenter(), c->GetRadius(), p->GetPosition())) return;
    Collider::triggerQueue.emplace(c, p);
    Collider::triggerQueue.emplace(p, c);
}


// Polygon - Polygon (WIP)
void isIntersection(std::shared_ptr<Polygon> poly1, std::shared_ptr<Polygon> poly2) {
    if (!Polygon_Polygon(poly1->GetVertices(), poly2->GetVertices())) return;
    Collider::triggerQueue.emplace(poly1, poly2);
    Collider::triggerQueue.emplace(poly2, poly1);
}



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




// wip
void findCollision(Vector2 point, std::shared_ptr<Line> line) {
    return;
};

// wip
void findCollision(std::shared_ptr<Point> point, std::shared_ptr<AABB> aabb) 
{
    if (AABB_Point(aabb->GetTopLeft(), aabb->GetBottomRight(), point->GetPosition())) {
        ///...
    }
    return;
};

// wip
void findCollision(std::shared_ptr<Point> point, std::shared_ptr<Circle> circle) 
{

    if (Circle_Point(circle->GetCenter(), circle->GetRadius(), point->GetPosition())) {
        ///...
    }
    return;
};

// wip
void findCollision(std::shared_ptr<Point> point, std::shared_ptr<Capsule> capsule) 
{
    if (Capsule_Point(capsule->GetCircleACenter(), capsule->GetCircleBCenter(), capsule->GetRadius(), point->GetPosition())) {
        ///...
    }
    return;
};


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

// ok но нужно подробнее изучить случай с 1 точкой контакта (not tested)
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

// wip
//void findCollision(std::shared_ptr<AABB> aabb1, std::shared_ptr<AABB> aabb2) {
//
//    //// Границы первого AABB
//    //const Vector2 aabb1_top_left = aabb1->GetTopLeft();  // Верхний левый угол
//    //const Vector2 aabb1_bottom_right = aabb1->GetBottomRight();       // Нижний правый угол
//    //const Vector2 aabb1_center = aabb1->GetCenter(); // Центр
//    //
//    //// Границы второго AABB
//    //const Vector2 aabb2_top_left = aabb2->GetTopLeft();
//    //const Vector2 aabb2_bottom_right = aabb2->GetBottomRight();
//    //const Vector2 aabb2_center = aabb2->GetCenter();
//
//    // Границы первого AABB
//    const Vector2 aabb1Pos = aabb1->GetTopLeft();     // Верхний левый угол
//    const Vector2 aabb1End = aabb1->GetBottomRight(); // Нижний правый угол
//    const Vector2 aabb1Center = aabb1->GetCenter();   // Центр
//
//    // Границы второго AABB
//    const Vector2 aabb2Pos = aabb2->GetTopLeft();
//    const Vector2 aabb2End = aabb2->GetBottomRight();
//    const Vector2 aabb2Center = aabb2->GetCenter(); 
//
//    // Логические флаги для проверки положения углов
//    const bool xAABB1PosLeftAABB2Pos = aabb1Pos.x < aabb2Pos.x;
//    const bool xAABB1EndLeftAABB2Pos = aabb1End.x < aabb2Pos.x;
//
//    const bool xAABB1PosLeftAABB2End = aabb1Pos.x < aabb2End.x;
//    const bool xAABB1EndLeftAABB2End = aabb1End.x < aabb2End.x;
//
//    const bool yAABB1PosLeftAABB2Pos = aabb1Pos.y < aabb2Pos.y;
//    const bool yAABB1EndLeftAABB2Pos = aabb1End.y < aabb2Pos.y;
//
//    const bool yAABB1EndLeftAABB2End = aabb1End.y < aabb2End.y;
//    const bool yAABB1PosLeftAABB2End = aabb1Pos.y < aabb2End.y;
//
//    // Проверка пересечения AABB на осях
//    // Если нет пересечения, возвращаем пустой объект
//    if (xAABB1EndLeftAABB2Pos || !xAABB1PosLeftAABB2End || yAABB1EndLeftAABB2Pos || !yAABB1PosLeftAABB2End) {
//        return;
//    }
//
//    Vector2 point1, point2;
//
//    // Полное включение aabb2 на оси X
//    if (xAABB1PosLeftAABB2Pos && !xAABB1EndLeftAABB2End) {
//        // aabb2 внутри aabb1
//        if (yAABB1PosLeftAABB2Pos && !yAABB1EndLeftAABB2End) {
//            // Центр aabb2 выше центра aabb1
//            if (aabb2Center.y < aabb1Center.y) {
//                // Центр aabb2 левее центра aabb1
//                if (aabb2Center.x < aabb1Center.x) {
//                    // Правый нижний угол aabb2 и Левый верхний угол aabb1
//                    point1 = aabb1Pos;
//                    point2 = aabb2End;
//                }
//                // Центр aabb2 правее центра aabb1
//                else {
//                    // Левый нижний угол aabb2 и Правый верхний угол aabb1
//                    point1 = { aabb1End.x, aabb1End.y - aabb1->size.y };
//                    point2 = { aabb2Pos.x, aabb2Pos.y + aabb2->size.y };
//                }
//            }
//            else {
//                // Центр aabb2 левее центра aabb1
//                if (aabb2Center.x < aabb1Center.x) {
//                    // Правый верхний угол aabb2 и Левый нижний угол aabb1
//                    point1 = { aabb1Pos.x, aabb1Pos.y + aabb1->size.y };
//                    point2 = { aabb2End.x, aabb2End.y - aabb2->size.y };
//                }
//                // Центр aabb2 правее центра aabb1
//                else {
//                    // Левый верхний угол aabb2 и Правый нижний угол aabb1
//                    point1 = aabb1End;
//                    point2 = aabb2Pos;
//                }
//                
//            }
//            return; // CollisionInfo(point1, point2, true);
//        }
//        // aabb2 сверху aabb1
//        if (yAABB1PosLeftAABB2End && !yAABB1EndLeftAABB2End) {
//            point2 = { aabb2End.x - aabb2->size.x / 2.f, aabb2End.y };
//            point1 = { point2.x, aabb1Pos.y };
//            return; // CollisionInfo(point1, point2, true);
//        }
//        // aabb2 снижу aabb1
//        if (yAABB1PosLeftAABB2Pos && !yAABB1EndLeftAABB2Pos) {
//            point2 = { aabb2Pos.x + aabb2->size.x / 2.f, aabb2Pos.y };
//            point1 = { point2.x, aabb1End.y };
//            return; // CollisionInfo(point1, point2, true);
//        }
//    }
//
//    // Полное включение aabb2 на оси Y
//    if (yAABB1PosLeftAABB2Pos && !yAABB1EndLeftAABB2End) {
//        // aabb2 левее aabb1
//        if (xAABB1PosLeftAABB2End && !xAABB1EndLeftAABB2End) {
//            point2 = { aabb2End.x, aabb2End.y - aabb2->size.y / 2.f };
//            point1 = { aabb1Pos.x, point2.y };
//            return; // CollisionInfo(point1, point2, true);
//        }        
//        // aabb2 правее aabb1
//        if (xAABB1PosLeftAABB2Pos && !xAABB1EndLeftAABB2Pos) {
//            point2 = { aabb2Pos.x, aabb2Pos.y + aabb2->size.y / 2.f };
//            point1 = { aabb1End.x, point2.y };
//            return; // CollisionInfo(point1, point2, true);
//        }
//    }
//
//    // Полное включение aabb1 на оси X
//    if (!xAABB1PosLeftAABB2Pos && xAABB1EndLeftAABB2End) {
//        // aabb1 внутри aabb2
//        if (!yAABB1PosLeftAABB2Pos && yAABB1EndLeftAABB2End) {
//            // Центр aabb1 выше центра aabb2
//            if (aabb1Center.y < aabb2Center.y) {
//                // Центр aabb1 левее центра aabb2
//                if (aabb1Center.x < aabb2Center.x) {
//                    // Левый верхний угол aabb2 и Правый нижний угол aabb1
//                    point1 = aabb1End;
//                    point2 = aabb2Pos;
//                }
//                // Центр aabb1 правее центра aabb2
//                else {
//                    // Правый верхний угол aabb2 и Левый нижний угол aabb1
//                    point1 = { aabb1Pos.x, aabb1Pos.y + aabb1->size.y };
//                    point2 = { aabb2End.x, aabb2End.y - aabb2->size.y };
//                }
//            }
//            // Центр aabb1 ниже центра aabb2
//            else {
//                // Центр aabb1 левее центра aabb2
//                if (aabb1Center.x < aabb2Center.x) {
//                    // Левый нижний угол aabb2 и Правый верхний угол aabb1
//                    point1 = { aabb1End.x, aabb1End.y - aabb1->size.y };
//                    point2 = { aabb2Pos.x, aabb2Pos.y + aabb2->size.y };
//                }
//                // Центр aabb1 правее центра aabb2
//                else {
//                    // Левый верхний угол aabb2 и Правый нижний угол aabb1
//                    point1 = aabb1Pos;
//                    point2 = aabb2End;
//                }
//            }
//            return;// CollisionInfo(point1, point2, true);
//        }
//        // aabb1 сверху aabb2
//        if (yAABB1PosLeftAABB2Pos && !yAABB1EndLeftAABB2Pos) {
//            point1 = { aabb1End.x - aabb1->size.x / 2.f, aabb1End.y };
//            point2 = { point1.x, aabb2Pos.y };
//            return;// CollisionInfo(point1, point2, true);
//        }
//        // aabb1 снижу aabb2
//        if (yAABB1PosLeftAABB2End && !yAABB1EndLeftAABB2End) {
//            point1 = { aabb1Pos.x + aabb1->size.x / 2.f, aabb1Pos.y };
//            point2 = { point1.x, aabb2End.y };
//            return;// CollisionInfo(point1, point2, true);
//        }
//    }
//
//    // Полное включение aabb1 на оси Y
//    if (!yAABB1PosLeftAABB2Pos && yAABB1EndLeftAABB2End) {
//        // aabb1 левее aabb2
//        if (xAABB1PosLeftAABB2Pos && !xAABB1EndLeftAABB2Pos) {
//            point1 = { aabb1End.x, aabb1End.y - aabb1->size.y / 2.f };
//            point2 = { aabb2Pos.x, point1.y };
//            return;// CollisionInfo(point1, point2, true);
//        }
//        // aabb1 правее aabb2
//        if (xAABB1PosLeftAABB2End && !xAABB1EndLeftAABB2End) {
//            point1 = { aabb1Pos.x, aabb1Pos.y + aabb1->size.y / 2.f };
//            point2 = { aabb2End.x, point1.y };
//            return;// CollisionInfo(point1, point2, true);
//        }
//    }
//
//    // Левая сторона aabb2
//    if (xAABB1PosLeftAABB2Pos && !xAABB1EndLeftAABB2Pos) {
//        // Левый верхний угол aabb2 и Правый нижний угол aabb1
//        if (yAABB1PosLeftAABB2Pos && !yAABB1EndLeftAABB2Pos) {
//            point1 = aabb1End;
//            point2 = aabb2Pos;
//            return;// CollisionInfo(point1, point2, true);
//        }
//        // Левый нижний угол aabb2 и Правый верхний угол aabb1
//        if (yAABB1PosLeftAABB2End && !yAABB1EndLeftAABB2End) {
//            point1 = { aabb1End.x, aabb1End.y - aabb1->size.y };
//            point2 = { aabb2Pos.x, aabb2Pos.y + aabb2->size.y };
//            return;// CollisionInfo(point1, point2, true);
//        }
//    }
//
//    // Правая сторона aabb2
//    if (xAABB1PosLeftAABB2End && !xAABB1EndLeftAABB2End) {
//        // Правый нижний угол aabb2 и Левый верхний угол aabb1
//        if (yAABB1PosLeftAABB2End && !yAABB1EndLeftAABB2End) {
//            point1 = aabb1Pos;
//            point2 = aabb2End;
//            return;// CollisionInfo(point1, point2, true);
//        }
//        // Правый верхний угол aabb2 и Левый нижний угол aabb1
//        if (yAABB1PosLeftAABB2Pos && !yAABB1EndLeftAABB2Pos) {
//            point1 = { aabb1Pos.x, aabb1Pos.y + aabb1->size.y };
//            point2 = { aabb2End.x, aabb2End.y - aabb2->size.y };
//            return;// CollisionInfo(point1, point2, true);
//        }
//    }
//
//    // Возвращаем информацию о столкновении
//    return;// CollisionInfo(point1, point2, true);
//}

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

// wip
void findCollision(std::shared_ptr<AABB> aabb, std::shared_ptr<Capsule> capsule) {
    // Границы AABB
    const Vector2 aabbMin = aabb->GetTopLeft();     // Верхний левый угол
    const Vector2 aabbMax = aabb->GetBottomRight(); // Нижний правый угол

    // Центры и радиусы капсулы
    const Vector2 capsuleCircleA = capsule->GetCircleACenter();
    const Vector2 capsuleCircleB = capsule->GetCircleBCenter();
    const float capsuleRadius = capsule->GetRadius();

    // 1. Находим ближайшую точку на AABB к капсуле
    // Используем ограничение точки капсулы в пределах границ AABB
    const Vector2 closestPointOnAABB = {
        std::max(aabbMin.x, std::min(capsuleCircleA.x, aabbMax.x)),
        std::max(aabbMin.y, std::min(capsuleCircleA.y, aabbMax.y))
    };

    // 2. Проверяем расстояние до сегмента капсулы (Capsule CircleA -> CircleB)
    const Vector2 capsuleSegment = capsuleCircleB - capsuleCircleA;
    float segmentLength = capsuleSegment.Length();

    // Проверка на нулевую длину сегмента
    if (segmentLength == 0.0f) {
        return; // CollisionInfo(closestPointOnAABB, capsuleCircleA, (closestPointOnAABB - capsuleCircleA).LengthSquared() <= capsuleRadius * capsuleRadius);
    }

    const Vector2 segmentDirection = capsuleSegment / segmentLength;

    // Проецируем ближайшую точку на сегмент капсулы
    float projection = (closestPointOnAABB - capsuleCircleA).DotProduct(segmentDirection);

    // Ограничиваем проекцию в пределах длины сегмента
    projection = std::clamp(projection, 0.0f, segmentLength);

    // 3. Находим ближайшую точку на границе капсулы (учитывая радиус) [Вычисляем точку на сегменте капсулы]
    const Vector2 closestPointOnCapsule = capsuleCircleA + segmentDirection * projection;

    // 4. Проверяем пересечение
    Vector2 collisionVector = closestPointOnAABB - closestPointOnCapsule;

    if (collisionVector.LengthSquared() <= capsuleRadius * capsuleRadius) {
        Vector2 point1 = closestPointOnAABB;
        Vector2 point2 = closestPointOnCapsule + collisionVector.SetNormalize() * capsuleRadius;
        return;// CollisionInfo(point1, point2, true);
    }
}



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



// (WIP)
void findCollision(std::shared_ptr<Polygon> polyA, std::shared_ptr<Polygon> polyB)
{
    // Получаем мировые вершины
    const std::vector<Vector2> vertsA = polyA->GetVertices();
    const std::vector<Vector2> vertsB = polyB->GetVertices();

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
            for (const auto& v : vertsA)
            {
                float proj = v.DotProduct(axis);
                minA = std::min(minA, proj);
                maxA = std::max(maxA, proj);
            }

            // Проекция B
            float minB = FLT_MAX;
            float maxB = -FLT_MAX;
            for (const auto& v : vertsB)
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
    ciA.thisCollider = polyA;
    ciA.otherCollider = polyB;
    ciA.normal = bestAxis;      // нормаль от A к B
    ciA.depth = minOverlap;     // глубина проникновения

    ciB.thisCollider = polyB;
    ciB.otherCollider = polyA;
    ciB.normal = bestAxis * -1.0f; // обратная нормаль
    ciB.depth = minOverlap;

    Collider::collisionQueue.push({ ciA, ciB });
}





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


void FindCollision(size_t hash1, std::shared_ptr<Collider> coll1, size_t hash2, std::shared_ptr<Collider> coll2) {
    
    //if (AndOrCompare(coll1, coll2, GetHashCode<Point>(), GetHashCode<AABB>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        findCollision(std::dynamic_pointer_cast<Point>(coll1), std::dynamic_pointer_cast<AABB>(coll2));
    //    })) return;
    //
    //if (AndOrCompare(coll1, coll2, GetHashCode<Point>(), GetHashCode<Circle>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        findCollision(std::dynamic_pointer_cast<Point>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
    //    })) return;
    //
    //if (AndOrCompare(coll1, coll2, GetHashCode<Point>(), GetHashCode<Capsule>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        findCollision(std::dynamic_pointer_cast<Point>(coll1), std::dynamic_pointer_cast<Capsule>(coll2));
    //    })) return ;
    //
    //
    //
    ////if (AndOrCompare(coll1, coll2, GetHashCode<Line>(), GetHashCode<Line>(),
    ////    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    ////    {
    ////        colisionInfo = findCollision(std::dynamic_pointer_cast<Line>(coll1), std::dynamic_pointer_cast<Line>(coll2));
    ////    })) return colisionInfo;
    //
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    //if (AndOrCompare(coll1, coll2, GetHashCode<Line>(), GetHashCode<AABB>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        findCollision(std::dynamic_pointer_cast<Line>(coll1), std::dynamic_pointer_cast<AABB>(coll2));
    //    })) return;
    
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Line>(), GetHashCode<Circle>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            findCollision(std::dynamic_pointer_cast<Line>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return;
    
    //if (AndOrCompare(coll1, coll2, GetHashCode<Line>(), GetHashCode<Capsule>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        findCollision(std::dynamic_pointer_cast<Line>(coll1), std::dynamic_pointer_cast<Capsule>(coll2));
    //    })) return;
    
    
    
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
    
    //if (AndOrCompare(coll1, coll2, GetHashCode<AABB>(), GetHashCode<Capsule>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        findCollision(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<Capsule>(coll2));
    //    })) return;
    
    
    
    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Circle>(), GetHashCode<Circle>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            findCollision(std::dynamic_pointer_cast<Circle>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return;
    
    //if (AndOrCompare(coll1, coll2, GetHashCode<Circle>(), GetHashCode<Capsule>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        findCollision(std::dynamic_pointer_cast<Circle>(coll1), std::dynamic_pointer_cast<Capsule>(coll2));
    //    })) return;
    //
    //
    //
    //if (AndOrCompare(coll1, coll2, GetHashCode<Capsule>(), GetHashCode<Capsule>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        findCollision(std::dynamic_pointer_cast<Capsule>(coll1), std::dynamic_pointer_cast<Capsule>(coll2));
    //    })) return;

    // (WIP)
    //if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Polygon>(), GetHashCode<Polygon>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        findCollision(std::dynamic_pointer_cast<Polygon>(coll1), std::dynamic_pointer_cast<Polygon>(coll2));
    //    })) return;

}


void IsIntersection(size_t hash1, std::shared_ptr<Collider> coll1, size_t hash2, std::shared_ptr<Collider> coll2) 
{

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Capsule>(), GetHashCode<Capsule>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<Capsule>(coll1), std::dynamic_pointer_cast<Capsule>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Capsule>(), GetHashCode<Point>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<Capsule>(coll1), std::dynamic_pointer_cast<Point>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Capsule>(), GetHashCode<Line>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<Capsule>(coll1), std::dynamic_pointer_cast<Line>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Capsule>(), GetHashCode<Circle>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<Capsule>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Capsule>(), GetHashCode<AABB>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<Capsule>(coll1), std::dynamic_pointer_cast<AABB>(coll2));
        })) return;


    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<AABB>(), GetHashCode<AABB>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<AABB>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<AABB>(), GetHashCode<Line>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<Line>(coll2));
        })) return;
    
    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<AABB>(), GetHashCode<Point>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<Point>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<AABB>(), GetHashCode<Circle>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return;


    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Circle>(), GetHashCode<Circle>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<Circle>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Circle>(), GetHashCode<Point>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<Circle>(coll1), std::dynamic_pointer_cast<Point>(coll2));
        })) return;

    if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Circle>(), GetHashCode<Line>(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            isIntersection(std::dynamic_pointer_cast<Circle>(coll1), std::dynamic_pointer_cast<Line>(coll2));
        })) return;


    // (WIP)
    //if (AndOrCompare(coll1, coll2, hash1, hash2, GetHashCode<Polygon>(), GetHashCode<Polygon>(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        isIntersection(std::dynamic_pointer_cast<Polygon>(coll1), std::dynamic_pointer_cast<Polygon>(coll2));
    //    })) return;

}