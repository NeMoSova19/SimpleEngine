#include <Engine/Window/View2D.hpp>
#include <Engine/Window/View3D.hpp>

void View2D::SetPosition(Vector2 pos)
{
    position.x = pos.x;
    position.y = pos.y;
    needUpdateView = true;
}

void View2D::Move(Vector2 delta)
{
    position.x += delta.x;
    position.y += delta.y;
    needUpdateView = true;
}

void View2D::SetRotation(float angle)
{
    rotation = glm::radians(angle);
    needUpdateView = true;
}

void View2D::SetHeight(float h)
{
    height = h;
    needUpdateProj = true;
}

void View2D::SetAspectRatio(float ar)
{
    aspect = ar;
    needUpdateProj = true;
}

void View2D::SetScale(float s)
{
    scale = s;
    needUpdateProj = true;
}

Vector2 View2D::GetPosition() const
{
    return Vector2(position.x, position.y);
}

float View2D::GetRotation() const
{
    return glm::degrees(rotation);
}

float View2D::GetHeight() const
{
    return height;
}

float View2D::GetWidth() const
{
    return aspect * height;
}

Vector2 View2D::GetSize() const
{
    return { aspect * height , height };
}

float View2D::GetAspectRatio() const
{
    return aspect;
}

float View2D::GetScale() const
{
    return scale;
}

const glm::mat4& View2D::GetProjectionMatrix() const
{
    if (needUpdateProj) UpdateProjection();
    return projectionMatrix;
}

const glm::mat4& View2D::GetViewMatrix() const
{
    if (needUpdateView) UpdateView();
    return viewMatrix;
}

void View2D::UpdateProjection() const
{
    needUpdateProj = false;
    float effectiveHalfHeight = (height * 0.5f) / scale;
    float effectiveHalfWidth = effectiveHalfHeight * aspect;
    projectionMatrix = glm::ortho(-effectiveHalfWidth, effectiveHalfWidth,
        -effectiveHalfHeight, effectiveHalfHeight,
        10000.0f, -10000.0f);
}

void View2D::UpdateView() const
{
    needUpdateView = false;
    viewMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(-position, 0.0f));
    viewMatrix = glm::rotate(viewMatrix, rotation, glm::vec3(0.0f, 0.0f, 1.0f));
}

glm::vec2 View2D::ScreenToWorld(const Vector2& screenPoint) const {
    return glm::inverse(projectionMatrix * viewMatrix) * glm::vec4(screenPoint.x, screenPoint.y, 0.0f, 1.0f);
}

void View2D::ZoomToPoint(float newScale, const Vector2& screenPoint) {
    // Преобразуем точку экрана в мировые координаты
    glm::vec2 worldPoint = ScreenToWorld(screenPoint);

    // Сохраняем старый масштаб
    float oldScale = scale;

    // Обновляем масштаб и проекцию
    scale = newScale;
    UpdateProjection();

    // Вычисляем смещение камеры
    glm::vec2 newWorldPoint = ScreenToWorld(screenPoint);
    glm::vec2 delta = newWorldPoint - worldPoint;

    // Корректируем позицию камеры
    position.x += delta.x;
    position.y += delta.y;
    UpdateView();
}

void View2D::CopyFromView3D(View3D const& view)
{
    position.x = view.position.x;
    position.y = view.position.y;
    needUpdateView = true;
}
