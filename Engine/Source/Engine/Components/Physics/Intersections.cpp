#include <Engine/Components/Physics/Intersections.hpp>
#include <Engine/Components/Physics/AABB.hpp>
#include <Engine/Components/Physics/Circle.hpp>
#include <Engine/Components/Physics/Ellipse.hpp>
#include <Engine/Components/Physics/Line.hpp>

#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/GameObject.hpp>

#include <numbers>

CollisionInfo findCollision(Vector2 point1, Vector2 point2) {
    if (point1 == point2) return CollisionInfo(point1, point2, true);
    return CollisionInfo();
};

//Сделать
CollisionInfo findCollision(Vector2 point, std::shared_ptr<Line> line) {


    return CollisionInfo();
};

//Сделать
CollisionInfo findCollision(Vector2 point, std::shared_ptr<AABB> aabb) {


    return CollisionInfo();
};

//Сделать
CollisionInfo findCollision(Vector2 point, std::shared_ptr<Circle> circle) {


    return CollisionInfo();
};

//Сделать
CollisionInfo findCollision(Vector2 point, std::shared_ptr<Ellipse> ellipse) {


    return CollisionInfo();
};





CollisionInfo findCollision(std::shared_ptr<Line> line1, std::shared_ptr<Line> line2)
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
//CollisionInfo findCollision(std::shared_ptr<Line> line, std::shared_ptr<AABB> aabb) {
//    // Центр и вершины прямоугольника AABB
//    const Vector2 rect_center = aabb->GetGlobalCenter();
//    const Vector2 vertices[4] = {
//        aabb->GetGlobalPosition(),  // левая верхняя
//        Vector2(aabb->GetGlobalEnd().x, aabb->GetGlobalPosition().y), // правая верхняя
//        aabb->GetGlobalEnd(), // правая нижняя
//        Vector2(aabb->GetGlobalPosition().x, aabb->GetGlobalEnd().y) // левая нижняя
//    };
//
//    // Вектор направления линии и нормаль к линии
//    Vector2 line_dir = line->getVector();
//    line_dir.normalize();
//    Vector2 normal(-line_dir.y, line_dir.x); // Перпендикулярный вектор (нормаль к линии)
//
//    const float proj_rect_center = rect_center.dot_product(normal);
//
//    // Находим проекции всех четырех вершин AABB на нормаль линии
//    float min_proj_normal = std::numeric_limits<float>::infinity();
//    float max_proj_normal = -std::numeric_limits<float>::infinity();
//    for (const Vector2& vertex : vertices) {
//        float proj = vertex.dot_product(normal) - proj_rect_center;
//        min_proj_normal = std::min(min_proj_normal, proj);
//        max_proj_normal = std::max(max_proj_normal, proj);
//    }
//
//    // Определяем, лежит ли 0 в диапазоне [min_proj_normal, max_proj_normal]
//    if (min_proj_normal > 0 || max_proj_normal < 0) {
//        return CollisionInfo(); // Нет пересечения
//    }
//
//    // Находим проекции всех четырех вершин AABB на направление линии
//    float min_proj_line = std::numeric_limits<float>::infinity();
//    float max_proj_line = -std::numeric_limits<float>::infinity();
//    for (const Vector2& vertex : vertices) {
//        float proj = vertex.dot_product(line_dir);
//        min_proj_line = std::min(min_proj_line, proj);
//        max_proj_line = std::max(max_proj_line, proj);
//    }
//
//    // Находим проекции концов линии на направление line_dir
//    float proj_lineA = line->pointA.dot_product(line_dir);
//    float proj_lineB = line->pointB.dot_product(line_dir);
//
//    // Если линия бесконечна с одной стороны, расширяем диапазон проекций
//    if (line->infA) {
//        proj_lineA = -std::numeric_limits<float>::infinity();
//    }
//    if (line->infB) {
//        proj_lineB = std::numeric_limits<float>::infinity();
//    }
//
//    // Определяем, пересекаются ли отрезки [proj_lineA, proj_lineB] и [min_proj_line, max_proj_line]
//    float min_proj_line_segment = std::min(proj_lineA, proj_lineB);
//    float max_proj_line_segment = std::max(proj_lineA, proj_lineB);
//    if (max_proj_line_segment < min_proj_line || min_proj_line_segment > max_proj_line) {
//        return CollisionInfo(); // Нет пересечения
//    }
//
//    // Находим точку пересечения на линии, ближайшую к центру AABB
//    Vector2 closest_point = line->pointA + line_dir * ((rect_center - line->pointA).dot_product(line_dir));
//
//    // Находим точку `point2` на AABB, которая максимально удалена от линии
//    Vector2 farthest_point;
//    float max_distance = -std::numeric_limits<float>::infinity();
//
//    //Доделать: Брать точку на AABB с наим.(наиб.) проекц.
//    //Обработать случаи с параллельной Line одной из сторон AABB
//    for (const Vector2& vertex : vertices) {
//        float distance = (vertex - closest_point).dot_product(normal);
//        if (distance > max_distance) {
//            max_distance = distance;
//            farthest_point = vertex;
//        }
//    }
//
//
//    return CollisionInfo(closest_point, farthest_point, true);
//}

//Fix
CollisionInfo findCollision(std::shared_ptr<Line> line, std::shared_ptr<AABB> aabb) {
    // Центр и вершины прямоугольника AABB
    const Vector2 rect_center = aabb->GetGlobalCenter();
    const Vector2 vertices[4] = {
        aabb->GetGlobalPosition(),  // Левая верхняя
        Vector2(aabb->GetGlobalEnd().x, aabb->GetGlobalPosition().y), // Правая верхняя
        aabb->GetGlobalEnd(), // Правая нижняя
        Vector2(aabb->GetGlobalPosition().x, aabb->GetGlobalEnd().y) // Левая нижняя
    };

    // Вектор направления линии и нормаль к линии
    Vector2 line_dir = line->getVector();
    line_dir.normalize();
    Vector2 normal(-line_dir.y, line_dir.x); // Перпендикулярный вектор (нормаль к линии)

    // Смещение центра прямоугольника на нормаль
    const float proj_rect_center = rect_center.dot_product(normal);

    // Находим проекции всех четырех вершин AABB на нормаль линии
    float min_proj_normal = std::numeric_limits<float>::infinity();
    float max_proj_normal = -std::numeric_limits<float>::infinity();
    for (const Vector2& vertex : vertices) {
        float proj = vertex.dot_product(normal) - proj_rect_center;
        min_proj_normal = std::min(min_proj_normal, proj);
        max_proj_normal = std::max(max_proj_normal, proj);
    }

    // Если диапазон проекций AABB не содержит 0, пересечения нет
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

    // Определяем пересечение диапазонов проекций
    float min_proj_line_segment = std::min(proj_lineA, proj_lineB);
    float max_proj_line_segment = std::max(proj_lineA, proj_lineB);
    if (max_proj_line_segment < min_proj_line || min_proj_line_segment > max_proj_line) {
        return CollisionInfo(); // Нет пересечения
    }

    // Находим точку пересечения на линии, ближайшую к центру AABB
    Vector2 closest_point = line->pointA + line_dir * ((rect_center - line->pointA).dot_product(line_dir));

    // Корректируем ближайшую точку, чтобы она лежала в пределах линии
    if (!line->infA && (closest_point - line->pointA).dot_product(line_dir) < 0) {
        closest_point = line->pointA;
    }
    if (!line->infB && (closest_point - line->pointB).dot_product(line_dir) > 0) {
        closest_point = line->pointB;
    }

    // Находим точку point2 на AABB, которая максимально удалена от линии
    Vector2 farthest_point;
    float new_distance = -std::numeric_limits<float>::infinity();

    if (closest_point.x <= rect_center.x) {
        for (const Vector2& vertex : vertices) {
            float distance = (vertex - closest_point).dot_product(normal);
            if (distance > new_distance) {
                new_distance = distance;
                farthest_point = vertex;
            }
        }
    }
    else {
        new_distance = std::numeric_limits<float>::infinity();
        for (const Vector2& vertex : vertices) {
            float distance = (vertex - closest_point).dot_product(normal);
            if (distance < new_distance) {
                new_distance = distance;
                farthest_point = vertex;
            }
        }
    }



    // Возвращаем информацию о пересечении
    return CollisionInfo(closest_point, farthest_point, true);
}

//Done
CollisionInfo findCollision(std::shared_ptr<Line> line, std::shared_ptr<Circle> circle) {
    // Получаем данные линии и окружности
    const Vector2 linePointA = line->GetGlobalPointA();
    const Vector2 linePointB = line->GetGlobalPointB();
    const Vector2 circleCenter = circle->GetGlobalCenter();

    // Вектор направления линии
    Vector2 lineDir = linePointB - linePointA;
    const float lineLength = lineDir.length();
    lineDir.normalize();

    // Проекция центра окружности на линию
    Vector2 centerToLineStart = circleCenter - linePointA;
    float t = centerToLineStart.dot_product(lineDir); // Параметр вдоль линии

    // Ограничиваем t для обработки отрезков
    if (!line->infA && t < 0) t = 0;
    if (!line->infB && t > lineLength) t = lineLength;

    // Находим ближайшую точку на линии
    const Vector2 point1 = linePointA + lineDir * t;

    // Вектор от центра окружности к ближайшей точке
    Vector2 centerToPoint1 = point1 - circleCenter;

    // Если точка внутри окружности, то пересечения нет
    if (centerToPoint1.length_squared() > circle->GetSquaredRadius()) {
        return CollisionInfo(); // Пересечения нет
    }

    // Нормализуем вектор от центра окружности к точке
    centerToPoint1.normalize();

    // Найти ближайшую точку на окружности к point1
    Vector2 point2 = circleCenter + centerToPoint1 * circle->radius;

    // Возвращаем информацию о коллизии
    return CollisionInfo(point1, point2, true);
}

//Fix
CollisionInfo findCollision(std::shared_ptr<Line> line, std::shared_ptr<Ellipse> ellipse) {
    const Vector2 linePointA = line->GetGlobalPointA();
    const Vector2 linePointB = line->GetGlobalPointB();
    const Vector2 ellipseCenter = ellipse->GetGlobalCenter();

    // Вектор направления линии
    Vector2 lineDir = linePointB - linePointA;
    const float lineLength = lineDir.length();
    lineDir.normalize();

    // Проекция центра окружности на линию
    Vector2 centerToLineStart = ellipseCenter - linePointA;
    float t = centerToLineStart.dot_product(lineDir); // Параметр вдоль линии

    // Ограничиваем t для обработки отрезков
    if (!line->infA && t < 0) t = 0;
    if (!line->infB && t > lineLength) t = lineLength;

    // Находим ближайшую точку на линии
    const Vector2 point1 = linePointA + lineDir * t;

    // Вектор от центра окружности к ближайшей точке
    Vector2 centerToPoint1 = point1 - ellipseCenter;

    const float angle = std::atan2(centerToPoint1.y, centerToPoint1.x);

    const float ellipseSquaredRadius = ellipse->GetSquaredRadius(angle);
    const float ellipseRadius = std::sqrt(ellipseSquaredRadius);

    // Если точка внутри окружности, то пересечения нет
    if (centerToPoint1.length_squared() > ellipseSquaredRadius) {
        return CollisionInfo(); // Пересечения нет
    }

    // Нормализуем вектор от центра окружности к точке
    centerToPoint1.normalize();

    // Найти ближайшую точку на окружности к point1
    Vector2 point2 = ellipseCenter + centerToPoint1 * ellipseRadius;

    // Возвращаем информацию о коллизии
    return CollisionInfo(point1, point2, true);
};




//Сделать
CollisionInfo findCollision(std::shared_ptr<AABB> aabb1, std::shared_ptr<AABB> aabb2) {


    return CollisionInfo();
};

//Fixed
CollisionInfo findCollision(std::shared_ptr<AABB> aabb, std::shared_ptr<Circle> circle) {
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
    const float distX = circleCenter.x - testX;
    const float distY = circleCenter.y - testY;

    const Vector2 point1(testX, testY);
    Vector2 offset = circleCenter - point1;
    offset.normalize();
    const Vector2 point2 = circleCenter - offset * circle->radius;

    return CollisionInfo(point1, point2, distX * distX + distY * distY <= circle->GetSquaredRadius());
}


CollisionInfo findCollision(std::shared_ptr<AABB> aabb, std::shared_ptr<Ellipse> ellipse) {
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
    const Vector2 point1(testX, testY);
    Vector2 offset = ellipseCenter - point1;
    const float distanceSquared = offset.length_squared();

    // Если расстояние больше, чем радиус эллипса в данном направлении, пересечения нет
    const float ellipseRadiusSquared = ellipse->GetSquaredRadius(std::atan2(offset.y, offset.x));
    const float ellipseRadius = std::sqrt(ellipseRadiusSquared);

    // Если пересечение есть, находим точки пересечения
    offset.normalize();
    Vector2 point2 = ellipseCenter - offset * ellipseRadius;

    // Возвращаем информацию о пересечении
    return CollisionInfo(point1, point2, distanceSquared <= ellipseRadiusSquared);
}



CollisionInfo findCollision(std::shared_ptr<Circle> circle1, std::shared_ptr<Circle> circle2) {
    // Вычисляем квадрат евклидова расстояния между центрами
    const Vector2 circleCenter1 = circle1->GetGlobalCenter();
    const Vector2 circleCenter2 = circle2->GetGlobalCenter();

    float dist_squared = (circleCenter1 - circleCenter2).length_squared();
    float radius_sum = circle1->radius + circle2->radius;

    // Проверяем условие столкновения (сравнение квадратов для оптимизации)
    if (dist_squared < radius_sum * radius_sum) {
        // Определяем направление от центра первой окружности ко второй окружности
        Vector2 direction = (circleCenter2 - circleCenter1).normalize();

        // Находим точку на окружности 1, ближайшую к центру окружности 2
        Vector2 point1 = circleCenter1 + direction * circle1->radius;

        // Находим точку на окружности 2, ближайшую к центру окружности 1
        Vector2 point2 = circleCenter2 - direction * circle2->radius;

        // Возвращаем информацию о столкновении
        return CollisionInfo(point1, point2, true);
    }

    // Если окружности не пересекаются, возвращаем информацию о столкновении с collided = false
    return CollisionInfo();
};


CollisionInfo findCollision(std::shared_ptr<Circle> circle, std::shared_ptr<Ellipse> ellipse) {
    // Смещение от центра эллипса до центра окружности
    const Vector2 circleCenter = circle->GetGlobalCenter();
    const Vector2 ellipseCenter = ellipse->GetGlobalCenter();

    Vector2 offset = ellipseCenter - circleCenter;

    // Находим точку на границе эллипса под этим углом
    const Vector2 point2 = ellipse->GetPointFromAngle(std::atan2(offset.y, -offset.x));

    // Рассчитываем расстояние от центра окружности до найденной точки на эллипсе
    const float distance = (point2 - circleCenter).length_squared();

    // Определяем точку на окружности, ближайшую к эллипсу
    offset.normalize();
    Vector2 point1 = circleCenter + offset * circle->radius;

    // Возвращаем информацию о пересечении
    return CollisionInfo(point1, point2, distance <= circle->GetSquaredRadius());
}

//CollisionInfo findCollision(std::shared_ptr<Circle> circle, std::shared_ptr<Ellipse> ellipse) {
//    // Центры окружности и эллипса
//    const Vector2 circleCenter = circle->GetGlobalCenter();
//    const Vector2 ellipseCenter = ellipse->GetGlobalCenter();
//
//    // Массив контрольных точек эллипса
//    std::vector<Vector2> ellipsePoints = {
//        (ellipse->radius.x > ellipse->radius.y) ? Vector2(ellipseCenter.x - ellipse->radius.y, ellipseCenter.y) : Vector2(ellipseCenter.x, ellipseCenter.y - ellipse->radius.x),
//        (ellipse->radius.x > ellipse->radius.y) ? Vector2(ellipseCenter.x - ellipse->radius.y * 0.5, ellipseCenter.y) : Vector2(ellipseCenter.x, ellipseCenter.y - ellipse->radius.x * 0.5),
//        ellipseCenter,
//        (ellipse->radius.x > ellipse->radius.y) ? Vector2(ellipseCenter.x + ellipse->radius.y * 0.5, ellipseCenter.y) : Vector2(ellipseCenter.x, ellipseCenter.y + ellipse->radius.x * 0.5),
//        (ellipse->radius.x > ellipse->radius.y) ? Vector2(ellipseCenter.x + ellipse->radius.y, ellipseCenter.y) : Vector2(ellipseCenter.x, ellipseCenter.y + ellipse->radius.x)
//    };
//
//    // Переменные для хранения минимального расстояния и соответствующих точек
//    float minDistance = std::numeric_limits<float>::max();
//    Vector2 bestEllipsePoint;
//    Vector2 bestCirclePoint;
//
//
//    // Проверяем каждую точку эллипса
//    for (const auto& ellipsePoint : ellipsePoints) {
//        // Направление от центра окружности к точке на эллипсе
//        Vector2 direction = ellipsePoint - circleCenter;
//        float distance = direction.length_squared();
//
//        // Если расстояние меньше текущего минимума
//        if (distance < minDistance) {
//            minDistance = distance;
//
//            // Нормализуем направление
//            direction.normalize();
//
//            // Вычисляем точку на окружности (point1)
//            bestCirclePoint = circleCenter + direction * circle->radius;
//
//            // Сохраняем текущую точку на эллипсе (point2)
//            bestEllipsePoint = ellipsePoint;
//        }
//    }
//
//    // Возвращаем информацию о пересечении
//    return CollisionInfo(bestCirclePoint, bestEllipsePoint, (bestEllipsePoint - circleCenter).length_squared() <= circle->GetSquaredRadius());
//}




CollisionInfo findCollision(std::shared_ptr<Ellipse> ellipse1, std::shared_ptr<Ellipse> ellipse2) {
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
    return CollisionInfo(point1, point2, distance <= ellipse2->GetSquaredRadius(angle2));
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



CollisionInfo FindCollision(std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2) {
    CollisionInfo colisionInfo;


    //if (AndOrCompare(coll1, coll2, Line::GetHashCode_(), Line::GetHashCode_(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        colisionInfo = findCollision(std::dynamic_pointer_cast<Line>(coll1), std::dynamic_pointer_cast<Line>(coll2));
    //    })) return colisionInfo;
    

    //if (AndOrCompare(coll1, coll2, Line::GetHashCode_(), AABB::GetHashCode_(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        colisionInfo = findCollision(std::dynamic_pointer_cast<Line>(coll1), std::dynamic_pointer_cast<AABB>(coll2));
    //    })) return colisionInfo;
    
    
    if (AndOrCompare(coll1, coll2, Line::GetHashCode_(), Circle::GetHashCode_(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            colisionInfo = findCollision(std::dynamic_pointer_cast<Line>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return colisionInfo;
    
    
    //if (AndOrCompare(coll1, coll2, Line::GetHashCode_(), Ellipse::GetHashCode_(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        colisionInfo = findCollision(std::dynamic_pointer_cast<Line>(coll1), std::dynamic_pointer_cast<Ellipse>(coll2));
    //    })) return colisionInfo;



    //if (AndOrCompare(coll1, coll2, AABB::GetHashCode_(), AABB::GetHashCode_(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        colisionInfo = findCollision(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<AABB>(coll2));
    //    })) return colisionInfo;


    if (AndOrCompare(coll1, coll2, AABB::GetHashCode_(), Circle::GetHashCode_(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            colisionInfo = findCollision(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return colisionInfo;


    if (AndOrCompare(coll1, coll2, AABB::GetHashCode_(), Ellipse::GetHashCode_(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            colisionInfo = findCollision(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<Ellipse>(coll2));
        })) return colisionInfo;



    if (AndOrCompare(coll1, coll2, Circle::GetHashCode_(), Circle::GetHashCode_(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            colisionInfo = findCollision(std::dynamic_pointer_cast<Circle>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return colisionInfo;
    
    
    if (AndOrCompare(coll1, coll2, Circle::GetHashCode_(), Ellipse::GetHashCode_(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            colisionInfo = findCollision(std::dynamic_pointer_cast<Circle>(coll1), std::dynamic_pointer_cast<Ellipse>(coll2));
        })) return colisionInfo;
    
    
    
    if (AndOrCompare(coll1, coll2, Ellipse::GetHashCode_(), Ellipse::GetHashCode_(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            colisionInfo = findCollision(std::dynamic_pointer_cast<Ellipse>(coll1), std::dynamic_pointer_cast<Ellipse>(coll2));
        })) return colisionInfo;



    return CollisionInfo();
}


bool IsIntersection(std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2) {

    return false;
}