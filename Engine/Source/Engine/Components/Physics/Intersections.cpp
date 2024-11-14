#include <Engine/Components/Physics/Intersections.hpp>

CollisionInfo::CollisionInfo(const Vector2& a, const Vector2& b, const bool inters) : pointA(a), pointB(b), intersection(inters) {};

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


//Доделать
CollisionInfo findIntersection(std::shared_ptr<Line> line, std::shared_ptr<Circle> circle) {


    return CollisionInfo();
};


CollisionInfo findIntersection(std::shared_ptr<AABB> aabb, std::shared_ptr<Circle> circle) {
    // Находим центр прямоугольника на основе его верхней левой и нижней правой точки
    const Vector2 rect_center = (aabb->position + aabb->end) * 0.5f;

    // Смещение центра окружности относительно центра прямоугольника
    Vector2 offset = circle->center - rect_center;

    // Определяем минимальное соотношение для корректировки точки пересечения
    float ratio;
    if (offset.x == 0) {
        ratio = (aabb->end.y - aabb->position.y) / 2.0f / abs(offset.y);
    }
    else if (offset.y == 0) {
        ratio = (aabb->end.x - aabb->position.x) / 2.0f / abs(offset.x);
    }
    else {
        ratio = std::min((aabb->end.x - aabb->position.x) / 2.0f / abs(offset.x),
                         (aabb->end.y - aabb->position.y) / 2.0f / abs(offset.y));
    }

    // Вычисляем ближайшую точку на границе прямоугольника (point1)
    const Vector2 point1 = rect_center + (offset * ratio);

    // Масштабируем вектор до длины радиуса окружности и находим точку на окружности (point2)
    offset.normalize();
    const Vector2 point2 = circle->center - offset * circle->radius;

    // Проверка на пересечение
    const float distance = (point1 - point2).length();
    if (distance <= circle->radius) {
        return CollisionInfo(point1, point2, true); // Есть пересечение
    }

    return CollisionInfo(point1, point2); // Пересечения нет
}

CollisionInfo findIntersection(std::shared_ptr<Circle> circle, std::shared_ptr<Ellipse> ellipse) {
    // Смещение от центра эллипса до центра окружности
    float dx = circle->center.x - ellipse->center.x;
    float dy = circle->center.y - ellipse->center.y;

    // Угол от центра эллипса к центру окружности
    float angle = std::atan2(-dy, dx);

    // Находим точку на границе эллипса под этим углом
    Vector2 point2 = ellipse->pointFromAngle(angle);

    // Рассчитываем расстояние от центра окружности до найденной точки на эллипсе
    float distance = (point2 - circle->center).length();

    // Определяем точку на окружности, ближайшую к эллипсу
    Vector2 offset = point2 - circle->center;
    offset.normalize();
    Vector2 point1 = circle->center + offset * circle->radius;

    // Возвращаем информацию о пересечении
    return CollisionInfo(point1, point2, distance <= circle->radius);
}


