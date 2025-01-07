#include <Engine/Components/Physics/Intersections.hpp>
#include <Engine/Components/Physics/AABB.hpp>
#include <Engine/Components/Physics/Circle.hpp>
#include <Engine/Components/Physics/Capsule.hpp>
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
CollisionInfo findCollision(Vector2 point, std::shared_ptr<Capsule> capsule) {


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

//Сделать
CollisionInfo findCollision(std::shared_ptr<Line> line, std::shared_ptr<Capsule> capsule) {

    return CollisionInfo();
}




CollisionInfo findCollision(std::shared_ptr<AABB> aabb1, std::shared_ptr<AABB> aabb2) {
    // Границы первого AABB
    const Vector2 aabb1Pos = aabb1->GetGlobalPosition();  // Верхний левый угол
    const Vector2 aabb1End = aabb1->GetGlobalEnd();       // Нижний правый угол
    const Vector2 aabb1Center = aabb1->GetGlobalCenter(); // Центр

    // Границы второго AABB
    const Vector2 aabb2Pos = aabb2->GetGlobalPosition();
    const Vector2 aabb2End = aabb2->GetGlobalEnd();
    const Vector2 aabb2Center = aabb2->GetGlobalCenter(); 

    // Логические флаги для проверки положения углов
    const bool xAABB1PosLeftAABB2Pos = aabb1Pos.x < aabb2Pos.x;
    const bool xAABB1EndLeftAABB2Pos = aabb1End.x < aabb2Pos.x;

    const bool xAABB1PosLeftAABB2End = aabb1Pos.x < aabb2End.x;
    const bool xAABB1EndLeftAABB2End = aabb1End.x < aabb2End.x;

    const bool yAABB1PosLeftAABB2Pos = aabb1Pos.y < aabb2Pos.y;
    const bool yAABB1EndLeftAABB2Pos = aabb1End.y < aabb2Pos.y;

    const bool yAABB1EndLeftAABB2End = aabb1End.y < aabb2End.y;
    const bool yAABB1PosLeftAABB2End = aabb1Pos.y < aabb2End.y;

    // Проверка пересечения AABB на осях
    // Если нет пересечения, возвращаем пустой объект
    if (xAABB1EndLeftAABB2Pos || !xAABB1PosLeftAABB2End || yAABB1EndLeftAABB2Pos || !yAABB1PosLeftAABB2End) {
        return CollisionInfo();
    }

    Vector2 point1, point2;

    // Полное включение aabb2 на оси X
    if (xAABB1PosLeftAABB2Pos && !xAABB1EndLeftAABB2End) {
        // aabb2 внутри aabb1
        if (yAABB1PosLeftAABB2Pos && !yAABB1EndLeftAABB2End) {
            // Центр aabb2 выше центра aabb1
            if (aabb2Center.y < aabb1Center.y) {
                // Центр aabb2 левее центра aabb1
                if (aabb2Center.x < aabb1Center.x) {
                    // Правый нижний угол aabb2 и Левый верхний угол aabb1
                    point1 = aabb1Pos;
                    point2 = aabb2End;
                }
                // Центр aabb2 правее центра aabb1
                else {
                    // Левый нижний угол aabb2 и Правый верхний угол aabb1
                    point1 = { aabb1End.x, aabb1End.y - aabb1->size.y };
                    point2 = { aabb2Pos.x, aabb2Pos.y + aabb2->size.y };
                }
            }
            else {
                // Центр aabb2 левее центра aabb1
                if (aabb2Center.x < aabb1Center.x) {
                    // Правый верхний угол aabb2 и Левый нижний угол aabb1
                    point1 = { aabb1Pos.x, aabb1Pos.y + aabb1->size.y };
                    point2 = { aabb2End.x, aabb2End.y - aabb2->size.y };
                }
                // Центр aabb2 правее центра aabb1
                else {
                    // Левый верхний угол aabb2 и Правый нижний угол aabb1
                    point1 = aabb1End;
                    point2 = aabb2Pos;
                }
                
            }
            return CollisionInfo(point1, point2, true);
        }
        // aabb2 сверху aabb1
        if (yAABB1PosLeftAABB2End && !yAABB1EndLeftAABB2End) {
            point2 = { aabb2End.x - aabb2->size.x / 2.f, aabb2End.y };
            point1 = { point2.x, aabb1Pos.y };
            return CollisionInfo(point1, point2, true);
        }
        // aabb2 снижу aabb1
        if (yAABB1PosLeftAABB2Pos && !yAABB1EndLeftAABB2Pos) {
            point2 = { aabb2Pos.x + aabb2->size.x / 2.f, aabb2Pos.y };
            point1 = { point2.x, aabb1End.y };
            return CollisionInfo(point1, point2, true);
        }
    }

    // Полное включение aabb2 на оси Y
    if (yAABB1PosLeftAABB2Pos && !yAABB1EndLeftAABB2End) {
        // aabb2 левее aabb1
        if (xAABB1PosLeftAABB2End && !xAABB1EndLeftAABB2End) {
            point2 = { aabb2End.x, aabb2End.y - aabb2->size.y / 2.f };
            point1 = { aabb1Pos.x, point2.y };
            return CollisionInfo(point1, point2, true);
        }        
        // aabb2 правее aabb1
        if (xAABB1PosLeftAABB2Pos && !xAABB1EndLeftAABB2Pos) {
            point2 = { aabb2Pos.x, aabb2Pos.y + aabb2->size.y / 2.f };
            point1 = { aabb1End.x, point2.y };
            return CollisionInfo(point1, point2, true);
        }
    }

    // Полное включение aabb1 на оси X
    if (!xAABB1PosLeftAABB2Pos && xAABB1EndLeftAABB2End) {
        // aabb1 внутри aabb2
        if (!yAABB1PosLeftAABB2Pos && yAABB1EndLeftAABB2End) {
            // Центр aabb1 выше центра aabb2
            if (aabb1Center.y < aabb2Center.y) {
                // Центр aabb1 левее центра aabb2
                if (aabb1Center.x < aabb2Center.x) {
                    // Левый верхний угол aabb2 и Правый нижний угол aabb1
                    point1 = aabb1End;
                    point2 = aabb2Pos;
                }
                // Центр aabb1 правее центра aabb2
                else {
                    // Правый верхний угол aabb2 и Левый нижний угол aabb1
                    point1 = { aabb1Pos.x, aabb1Pos.y + aabb1->size.y };
                    point2 = { aabb2End.x, aabb2End.y - aabb2->size.y };
                }
            }
            // Центр aabb1 ниже центра aabb2
            else {
                // Центр aabb1 левее центра aabb2
                if (aabb1Center.x < aabb2Center.x) {
                    // Левый нижний угол aabb2 и Правый верхний угол aabb1
                    point1 = { aabb1End.x, aabb1End.y - aabb1->size.y };
                    point2 = { aabb2Pos.x, aabb2Pos.y + aabb2->size.y };
                }
                // Центр aabb1 правее центра aabb2
                else {
                    // Левый верхний угол aabb2 и Правый нижний угол aabb1
                    point1 = aabb1Pos;
                    point2 = aabb2End;
                }
            }
            return CollisionInfo(point1, point2, true);
        }
        // aabb1 сверху aabb2
        if (yAABB1PosLeftAABB2Pos && !yAABB1EndLeftAABB2Pos) {
            point1 = { aabb1End.x - aabb1->size.x / 2.f, aabb1End.y };
            point2 = { point1.x, aabb2Pos.y };
            return CollisionInfo(point1, point2, true);
        }
        // aabb1 снижу aabb2
        if (yAABB1PosLeftAABB2End && !yAABB1EndLeftAABB2End) {
            point1 = { aabb1Pos.x + aabb1->size.x / 2.f, aabb1Pos.y };
            point2 = { point1.x, aabb2End.y };
            return CollisionInfo(point1, point2, true);
        }
    }

    // Полное включение aabb1 на оси Y
    if (!yAABB1PosLeftAABB2Pos && yAABB1EndLeftAABB2End) {
        // aabb1 левее aabb2
        if (xAABB1PosLeftAABB2Pos && !xAABB1EndLeftAABB2Pos) {
            point1 = { aabb1End.x, aabb1End.y - aabb1->size.y / 2.f };
            point2 = { aabb2Pos.x, point1.y };
            return CollisionInfo(point1, point2, true);
        }
        // aabb1 правее aabb2
        if (xAABB1PosLeftAABB2End && !xAABB1EndLeftAABB2End) {
            point1 = { aabb1Pos.x, aabb1Pos.y + aabb1->size.y / 2.f };
            point2 = { aabb2End.x, point1.y };
            return CollisionInfo(point1, point2, true);
        }
    }

    // Левая сторона aabb2
    if (xAABB1PosLeftAABB2Pos && !xAABB1EndLeftAABB2Pos) {
        // Левый верхний угол aabb2 и Правый нижний угол aabb1
        if (yAABB1PosLeftAABB2Pos && !yAABB1EndLeftAABB2Pos) {
            point1 = aabb1End;
            point2 = aabb2Pos;
            return CollisionInfo(point1, point2, true);
        }
        // Левый нижний угол aabb2 и Правый верхний угол aabb1
        if (yAABB1PosLeftAABB2End && !yAABB1EndLeftAABB2End) {
            point1 = { aabb1End.x, aabb1End.y - aabb1->size.y };
            point2 = { aabb2Pos.x, aabb2Pos.y + aabb2->size.y };
            return CollisionInfo(point1, point2, true);
        }
    }

    // Правая сторона aabb2
    if (xAABB1PosLeftAABB2End && !xAABB1EndLeftAABB2End) {
        // Правый нижний угол aabb2 и Левый верхний угол aabb1
        if (yAABB1PosLeftAABB2End && !yAABB1EndLeftAABB2End) {
            point1 = aabb1Pos;
            point2 = aabb2End;
            return CollisionInfo(point1, point2, true);
        }
        // Правый верхний угол aabb2 и Левый нижний угол aabb1
        if (yAABB1PosLeftAABB2Pos && !yAABB1EndLeftAABB2Pos) {
            point1 = { aabb1Pos.x, aabb1Pos.y + aabb1->size.y };
            point2 = { aabb2End.x, aabb2End.y - aabb2->size.y };
            return CollisionInfo(point1, point2, true);
        }
    }

    // Возвращаем информацию о столкновении
    return CollisionInfo(point1, point2, true);
}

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

//Сделать
CollisionInfo findCollision(std::shared_ptr<AABB> aabb, std::shared_ptr<Capsule> capsule) {

    return CollisionInfo();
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

CollisionInfo findCollision(std::shared_ptr<Circle> circle, std::shared_ptr<Capsule> capsule) {
    // Центры и радиусы
    const Vector2 circleCenter = circle->GetGlobalCenter();
    const Vector2 capsuleCircleA = capsule->GetCircleAGlobalCenter();
    const Vector2 capsuleCircleB = capsule->GetCircleBGlobalCenter();
    const float capsuleRadius = capsule->GetRadius();
    const float circleRadius = circle->GetRadius();

    // 1. Проверка расстояния до концов капсулы (окружности A и B)
    Vector2 closestPointOnCapsule = capsuleCircleA;
    float minDistanceSquared = (circleCenter - capsuleCircleA).length_squared();

    const float distanceToB = (circleCenter - capsuleCircleB).length_squared();

    if (distanceToB < minDistanceSquared) {
        closestPointOnCapsule = capsuleCircleB;
        minDistanceSquared = distanceToB;
    }

    // 2. Проверка расстояния до центрального сегмента капсулы
    Vector2 capsuleSegment = capsuleCircleB - capsuleCircleA;
    const float segmentLength = capsuleSegment.length();
    Vector2 segmentDirection = capsuleSegment.normalize();

    // Проецируем центр окружности на сегмент капсулы
    float projection = (circleCenter - capsuleCircleA).dot_product(segmentDirection);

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
    const float distanceToSegmentSquared = (circleCenter - pointOnSegment).length_squared();
    if (distanceToSegmentSquared < minDistanceSquared) {
        closestPointOnCapsule = pointOnSegment;
        minDistanceSquared = distanceToSegmentSquared;
    }

    // 3. Проверка пересечения
    const float combinedRadii = circleRadius + capsuleRadius;

    // 4. Вычисляем точки столкновения
    Vector2 collisionNormal = circleCenter - closestPointOnCapsule;
    if (collisionNormal.length_squared() > 0) {
        collisionNormal.normalize();
    }

    // `point1` — точка на окружности
    const Vector2 point1 = circleCenter - collisionNormal * circleRadius;

    // `point2` — точка на границе капсулы (учитываем радиус капсулы)
    const Vector2 point2 = closestPointOnCapsule + collisionNormal * capsuleRadius;

    // Возвращаем информацию о пересечении
    return CollisionInfo(point1, point2, minDistanceSquared <= combinedRadii * combinedRadii);
}



//Сделать
CollisionInfo findCollision(std::shared_ptr<Capsule> capsule1, std::shared_ptr<Capsule> capsule2) {

    return CollisionInfo();
}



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

    //if (AndOrCompare(coll1, coll2, Line::GetHashCode_(), Capsule::GetHashCode_(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        colisionInfo = findCollision(std::dynamic_pointer_cast<Line>(coll1), std::dynamic_pointer_cast<Capsule>(coll2));
    //    })) return colisionInfo;
    


    if (AndOrCompare(coll1, coll2, AABB::GetHashCode_(), AABB::GetHashCode_(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            colisionInfo = findCollision(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<AABB>(coll2));
        })) return colisionInfo;


    if (AndOrCompare(coll1, coll2, AABB::GetHashCode_(), Circle::GetHashCode_(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            colisionInfo = findCollision(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return colisionInfo;

    //if (AndOrCompare(coll1, coll2, AABB::GetHashCode_(), Capsule::GetHashCode_(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        colisionInfo = findCollision(std::dynamic_pointer_cast<AABB>(coll1), std::dynamic_pointer_cast<Capsule>(coll2));
    //    })) return colisionInfo;



    if (AndOrCompare(coll1, coll2, Circle::GetHashCode_(), Circle::GetHashCode_(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            colisionInfo = findCollision(std::dynamic_pointer_cast<Circle>(coll1), std::dynamic_pointer_cast<Circle>(coll2));
        })) return colisionInfo;

    if (AndOrCompare(coll1, coll2, Circle::GetHashCode_(), Capsule::GetHashCode_(),
        [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
        {
            colisionInfo = findCollision(std::dynamic_pointer_cast<Circle>(coll1), std::dynamic_pointer_cast<Capsule>(coll2));
        })) return colisionInfo;



    //if (AndOrCompare(coll1, coll2, Capsule::GetHashCode_(), Capsule::GetHashCode_(),
    //    [&](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
    //    {
    //        colisionInfo = findCollision(std::dynamic_pointer_cast<Capsule>(coll1), std::dynamic_pointer_cast<Capsule>(coll2));
    //    })) return colisionInfo;
    
       
    
   


    return CollisionInfo();
}


bool IsIntersection(std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2) {
    // Временная заглушка WIP
    return FindCollision(coll1, coll2).intersection;
}