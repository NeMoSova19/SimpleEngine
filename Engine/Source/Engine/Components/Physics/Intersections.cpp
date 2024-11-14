#include <Engine/Components/Physics/Intersections.hpp>
#include <Engine/Components/Physics/AABB.hpp>
#include <Engine/Components/Physics/Circle.hpp>
#include <Engine/Components/Physics/Ellipse.hpp>
#include <Engine/Components/Physics/Line.hpp>

#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/GameObject.hpp>

//#include <numbers>


CollisionInfo findIntersection(Vector2 point1, Vector2 point2) {
    if (point1 == point2) return CollisionInfo(point1, point2, true);
    return CollisionInfo();
};

//Сделать
CollisionInfo findIntersection(Vector2 point, std::shared_ptr<Line> line) {


    return CollisionInfo();
};

//Сделать
CollisionInfo findIntersection(Vector2 point, std::shared_ptr<AABB> aabb) {


    return CollisionInfo();
};

//Сделать
CollisionInfo findIntersection(Vector2 point, std::shared_ptr<Circle> circle) {


    return CollisionInfo();
};

//Сделать
CollisionInfo findIntersection(Vector2 point, std::shared_ptr<Ellipse> ellipse) {


    return CollisionInfo();
};





CollisionInfo findIntersection(std::shared_ptr<Line> line1, std::shared_ptr<Line> line2)
{
    // Получение направляющих и нормалей для обеих линий
    const Vector2 line1Normal = line1->getNormal();

    const Vector2 line2Vector = line2->getVector();
    const Vector2 line2Normal = line2->getNormal();

    const Vector2 l2pA_l1pA = line1->pointA - line2->pointA;

    // Проверка, параллельны ли линии
    const float d = line2Vector.dot_product(line1Normal);
    if (d == 0) {
        return CollisionInfo(); // Линии параллельны, пересечения нет
    }

    // Вычисляем параметры t и u
    const float t = l2pA_l1pA.dot_product(line1Normal) / d;
    const float u = l2pA_l1pA.dot_product(line2Normal) / d;

    // Проверка для отрезков
    if (!line1->infA && !line1->infB && !line2->infA && !line2->infB) {
        if (t >= 0 && t <= 1 && u >= 0 && u <= 1) {
            Vector2 point = line2->pointA + (line2Vector * t);
            return CollisionInfo(point, point, true);
        }
        return CollisionInfo();
    }

    // Проверка для линии и лучей
    const bool t_in_bounds = (line1->infA || t >= 0) && (line1->infB || t <= 1);
    const bool u_in_bounds = (line2->infA || u >= 0) && (line2->infB || u <= 1);

    // Если пересечение лежит в допустимых пределах для обоих направлений
    if (t_in_bounds && u_in_bounds) {
        Vector2 point = line2->pointA + (line2Vector * t);
        return CollisionInfo(point, point, true);
    }

    return CollisionInfo(); // Пересечения нет в пределах линий
}

//Доделать
CollisionInfo findIntersection(std::shared_ptr<Line> line, std::shared_ptr<AABB> aabb) {
    // Центр и вершины прямоугольника AABB
    const Vector2 rect_center = (aabb->position + aabb->end) * 0.5f;
    Vector2 vertices[4] = {
        aabb->position,  // левая верхняя
        Vector2(aabb->end.x, aabb->position.y), // правая верхняя
        aabb->end, // правая нижняя
        Vector2(aabb->position.x, aabb->end.y) // левая нижняя
    };

    // Вектор направления линии и нормаль к линии
    Vector2 line_dir = line->getVector();
    line_dir.normalize();
    Vector2 normal(-line_dir.y, line_dir.x); // Перпендикулярный вектор (нормаль к линии)

    const float proj_rect_center = rect_center.dot_product(normal);

    // Находим проекции всех четырех вершин AABB на нормаль линии
    float min_proj_normal = std::numeric_limits<float>::infinity();
    float max_proj_normal = -std::numeric_limits<float>::infinity();
    for (const Vector2& vertex : vertices) {
        float proj = vertex.dot_product(normal) - proj_rect_center;
        min_proj_normal = std::min(min_proj_normal, proj);
        max_proj_normal = std::max(max_proj_normal, proj);
    }

    // Определяем, лежит ли 0 в диапазоне [min_proj_normal, max_proj_normal]
    if (min_proj_normal > 0 || max_proj_normal < 0) {
        return CollisionInfo(); // Нет пересечения
    }

    // Находим проекции всех четырех вершин AABB на направление линии
    float min_proj_line = std::numeric_limits<float>::infinity();
    float max_proj_line = -std::numeric_limits<float>::infinity();
    for (const Vector2& vertex : vertices) {
        float proj = vertex.dot_product(line_dir);
        min_proj_line = std::min(min_proj_line, proj);
        max_proj_line = std::max(max_proj_line, proj);
    }

    // Находим проекции концов линии на направление line_dir
    float proj_lineA = line->pointA.dot_product(line_dir);
    float proj_lineB = line->pointB.dot_product(line_dir);

    // Если линия бесконечна с одной стороны, расширяем диапазон проекций
    if (line->infA) {
        proj_lineA = -std::numeric_limits<float>::infinity();
    }
    if (line->infB) {
        proj_lineB = std::numeric_limits<float>::infinity();
    }

    // Определяем, пересекаются ли отрезки [proj_lineA, proj_lineB] и [min_proj_line, max_proj_line]
    float min_proj_line_segment = std::min(proj_lineA, proj_lineB);
    float max_proj_line_segment = std::max(proj_lineA, proj_lineB);
    if (max_proj_line_segment < min_proj_line || min_proj_line_segment > max_proj_line) {
        return CollisionInfo(); // Нет пересечения
    }

    // Находим точку пересечения на линии, ближайшую к центру AABB
    Vector2 closest_point = line->pointA + line_dir * ((rect_center - line->pointA).dot_product(line_dir));

    // Находим точку `point2` на AABB, которая максимально удалена от линии
    Vector2 farthest_point;
    float max_distance = -std::numeric_limits<float>::infinity();

    //Доделать: Брать точку на AABB с наим.(наиб.) проекц.
    //Обработать случаи с параллельной Line одной из сторон AABB
    for (const Vector2& vertex : vertices) {
        float distance = (vertex - closest_point).dot_product(normal);
        std::cout << distance << '\n';
        if (distance > max_distance) {
            max_distance = distance;
            farthest_point = vertex;
        }
    }


    return CollisionInfo(closest_point, closest_point, true);
}

//Сделать
CollisionInfo findIntersection(std::shared_ptr<Line> line, std::shared_ptr<Circle> circle) {


    return CollisionInfo();
};

//Сделать
CollisionInfo findIntersection(std::shared_ptr<Line> line, std::shared_ptr<Ellipse> ellipse) {


    return CollisionInfo();
};



//Сделать
CollisionInfo findIntersection(std::shared_ptr<AABB> aabb1, std::shared_ptr<AABB> aabb2) {


    return CollisionInfo();
};


CollisionInfo findIntersection(std::shared_ptr<AABB> aabb, std::shared_ptr<Circle> circle) {
    // Находим центр прямоугольника на основе его верхней левой и нижней правой точки
    const Vector2 aabbPos = aabb->GetGlobalPosition();
    const Vector2 aabbCenter = aabb->GetGlobalCenter();
    const Vector2 circleCenter = circle->GetGlobalCenter();

    // Начальные значения для ближайшей точки на границе AABB к центру окружности
    float testX = circleCenter.x;
    float testY = circleCenter.y;

    // Проверяем, какая граница AABB ближе к центру окружности
    if (circleCenter.x < aabbPos.x) {
        testX = aabbPos.x;  // Левый край
    }
    else if (circleCenter.x > aabbPos.x + aabb->size.x) {
        testX = aabbPos.x + aabb->size.x;  // Правый край
    }

    if (circleCenter.y < aabbPos.y) {
        testY = aabbPos.y;  // Верхний край
    }
    else if (circleCenter.y > aabbPos.y + aabb->size.y) {
        testY = aabbPos.y + aabb->size.y;  // Нижний край
    }

    // Вычисляем расстояние от центра окружности до ближайшей точки на границе AABB
    float distX = circleCenter.x - testX;
    float distY = circleCenter.y - testY;
    float distance = distX * distX + distY * distY;

    Vector2 offset = circleCenter - aabbCenter;
    float ratio;
    if (offset.x == 0) {
        ratio = aabb->size.y / abs(offset.y);
    }
    else if (offset.y == 0) {
        ratio = aabb->size.x / abs(offset.x);
    }
    else {
        ratio = std::min(aabb->size.x / abs(offset.x), aabb->size.y / abs(offset.y));
    }
    ratio *= 0.5f;

    const Vector2 point1 = aabbCenter + offset * ratio;
    offset.normalize();
    const Vector2 point2 = circleCenter - offset * circle->radius;

    return CollisionInfo(point1, point2, distance <= circle->radius * circle->radius);
}


CollisionInfo findIntersection(std::shared_ptr<AABB> aabb, std::shared_ptr<Ellipse> ellipse) {
    // Получаем глобальные позиции центров AABB и эллипса
    const Vector2 aabbPos = aabb->GetGlobalPosition();
    const Vector2 aabbCenter = aabb->GetGlobalCenter();
    const Vector2 ellipseCenter = ellipse->GetGlobalCenter();

    // Инициализируем ближайшую точку как центр эллипса
    float testX = ellipseCenter.x;
    float testY = ellipseCenter.y;

    // Определяем ближайшую точку на границе AABB к центру эллипса
    if (ellipseCenter.x < aabbPos.x) {
        testX = aabbPos.x; // Левый край
    }
    else if (ellipseCenter.x > aabbPos.x + aabb->size.x) {
        testX = aabbPos.x + aabb->size.x; // Правый край
    }

    if (ellipseCenter.y < aabbPos.y) {
        testY = aabbPos.y; // Верхний край
    }
    else if (ellipseCenter.y > aabbPos.y + aabb->size.y) {
        testY = aabbPos.y + aabb->size.y; // Нижний край
    }

    // Вычисляем расстояние от центра эллипса до ближайшей точки на границе AABB
    Vector2 closestPoint(testX, testY);
    Vector2 offset = closestPoint - ellipseCenter;
    float distanceSquared = offset.length_squared();

    // Определяем угол от центра эллипса к ближайшей точке на границе AABB
    float angle = std::atan2(offset.y, offset.x);

    // Получаем радиус эллипса под этим углом
    float ellipseRadiusSquared = ellipse->GetSquaredRadius(angle);

    // Определяем точки для возврата
    Vector2 point1 = closestPoint;
    Vector2 point2 = ellipse->GetPointFromAngle(-angle);

    return CollisionInfo(point1, point2, distanceSquared <= ellipseRadiusSquared);
}




CollisionInfo findIntersection(std::shared_ptr<Circle> circle1, std::shared_ptr<Circle> circle2) {
    // Вычисляем квадрат евклидова расстояния между центрами
    float dist_squared = (circle1->center - circle2->center).length_squared();
    float radius_sum = circle1->radius + circle2->radius;

    // Проверяем условие столкновения (сравнение квадратов для оптимизации)
    if (dist_squared < radius_sum * radius_sum) {
        // Определяем направление от центра первой окружности ко второй окружности
        Vector2 direction = (circle2->center - circle1->center).normalize();

        // Находим точку на окружности 1, ближайшую к центру окружности 2
        Vector2 point1 = circle1->center + direction * circle1->radius;

        // Находим точку на окружности 2, ближайшую к центру окружности 1
        Vector2 point2 = circle2->center - direction * circle2->radius;

        // Возвращаем информацию о столкновении
        return CollisionInfo(point1, point2, true);
    }

    // Если окружности не пересекаются, возвращаем информацию о столкновении с collided = false
    return CollisionInfo();
};


CollisionInfo findIntersection(std::shared_ptr<Circle> circle, std::shared_ptr<Ellipse> ellipse) {
    // Смещение от центра эллипса до центра окружности
    const Vector2 circleCenter = circle->GetGlobalCenter();
    const Vector2 ellipseCenter = ellipse->GetGlobalCenter();

    // Угол от центра эллипса к центру окружности
    const float angle = std::atan2(ellipseCenter.y - circleCenter.y, circleCenter.x - ellipseCenter.x);

    // Находим точку на границе эллипса под этим углом
    const Vector2 point2 = ellipse->GetPointFromAngle(angle);

    // Рассчитываем расстояние от центра окружности до найденной точки на эллипсе
    const float distance = (point2 - circleCenter).length_squared();

    // Определяем точку на окружности, ближайшую к эллипсу
    Vector2 offset = ellipseCenter - circleCenter;
    offset.normalize();
    Vector2 point1 = circleCenter + offset * circle->radius;

    // Возвращаем информацию о пересечении
    return CollisionInfo(point1, point2, distance <= circle->GetSquaredRadius());
}



CollisionInfo findIntersection(std::shared_ptr<Ellipse> ellipse1, std::shared_ptr<Ellipse> ellipse2) {
    // Смещение от центра эллипса до центра другого
    const Vector2 ellipse1Center = ellipse1->GetGlobalCenter();
    const Vector2 ellipse2Center = ellipse2->GetGlobalCenter();

    // Угол от центра эллипса к центру другого
    const float angle1 = std::atan2(ellipse1Center.y - ellipse2Center.y, ellipse2Center.x - ellipse1Center.x);
    const float angle2 = std::atan2(ellipse2Center.y - ellipse1Center.y, ellipse1Center.x - ellipse2Center.x);

    // Находим точку на границе эллипса под этим углом
    const Vector2 point1 = ellipse1->GetPointFromAngle(angle1);
    const Vector2 point2 = ellipse2->GetPointFromAngle(angle2);

    // Рассчитываем расстояние от центра окружности до найденной точки на эллипсе
    const float distance = (point1 - ellipse2Center).length_squared();

    // Возвращаем информацию о пересечении
    return CollisionInfo(point1, point2, distance <= ellipse1->GetSquaredRadius(angle1) + ellipse2->GetSquaredRadius(angle2));
};



bool AndOrCompare(std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2, size_t hashType1, size_t hashType2, std::function<void(std::shared_ptr<Collider>, std::shared_ptr<Collider>)> func) {
    if (coll1->GetHashCode() == hashType1 && coll2->GetHashCode() == hashType2) {
        func(coll1, coll2);
        return true; 
    }
    if (coll1->GetHashCode() == hashType2 && coll2->GetHashCode() == hashType1) {
        func(coll2, coll1);
        return true;
    }
    return false;
}



CollisionInfo FindIntersection(std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2) {
    CollisionInfo colisionInfo;


    //if (AndOrCompare(coll1, coll2, Line::GetHashCode_(), Line::GetHashCode_(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        colisionInfo = findIntersection(std::dynamic_pointer_cast<Line>(coll1), std::dynamic_pointer_cast<Line>(coll2));
    //    })) return colisionInfo;
    //
    //
    //if (AndOrCompare(coll1, coll2, Line::GetHashCode_(), AABB::GetHashCode_(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        colisionInfo = findIntersection(std::dynamic_pointer_cast<Line>(coll1), std::dynamic_pointer_cast<AABB>(coll2));
    //    })) return colisionInfo;
    //
    //
    //if (AndOrCompare(coll1, coll2, Line::GetHashCode_(), Circle::GetHashCode_(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        colisionInfo = findIntersection(std::dynamic_pointer_cast<Line>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
    //    })) return colisionInfo;
    //
    //
    //if (AndOrCompare(coll1, coll2, Line::GetHashCode_(), Ellipse::GetHashCode_(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        colisionInfo = findIntersection(std::dynamic_pointer_cast<Line>(coll1), std::dynamic_pointer_cast<Ellipse>(coll2));
    //    })) return colisionInfo;



    //if (AndOrCompare(coll1, coll2, AABB::GetHashCode_(), AABB::GetHashCode_(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        colisionInfo = findIntersection(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<AABB>(coll2));
    //    })) return colisionInfo;


    if (AndOrCompare(coll1, coll2, AABB::GetHashCode_(), Circle::GetHashCode_(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            colisionInfo = findIntersection(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return colisionInfo;


    if (AndOrCompare(coll1, coll2, AABB::GetHashCode_(), Ellipse::GetHashCode_(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            colisionInfo = findIntersection(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<Ellipse>(coll2));
        })) return colisionInfo;



    if (AndOrCompare(coll1, coll2, Circle::GetHashCode_(), Circle::GetHashCode_(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            colisionInfo = findIntersection(std::dynamic_pointer_cast<Circle>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return colisionInfo;
    
    
    if (AndOrCompare(coll1, coll2, Circle::GetHashCode_(), Ellipse::GetHashCode_(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            colisionInfo = findIntersection(std::dynamic_pointer_cast<Circle>(coll1), std::dynamic_pointer_cast<Ellipse>(coll2));
        })) return colisionInfo;
    
    
    
    if (AndOrCompare(coll1, coll2, Ellipse::GetHashCode_(), Ellipse::GetHashCode_(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            colisionInfo = findIntersection(std::dynamic_pointer_cast<Ellipse>(coll1), std::dynamic_pointer_cast<Ellipse>(coll2));
        })) return colisionInfo;


    return CollisionInfo();
}