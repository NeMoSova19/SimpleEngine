#include <Engine/Window/View2D.hpp>
#include <Engine/Core/Vector2.hpp>      
#include <Engine/Core/Vector3.hpp>     
#include <glm/ext.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>
#include <Engine/Debug/Logger.hpp>

void View::SetPosition(Vector2 pos)
{
    position.x = pos.x;
    position.y = pos.y;
    needUpdateView = true;
}

void View::SetPosition(Vector3 pos)
{
    position.x = pos.x;
    position.y = pos.y;
    position.z = pos.z;
    needUpdateView = true;
}

void View::Move(Vector2 delta)
{
    position.x += delta.x;
    position.y += delta.y;
    needUpdateView = true;
}

void View::Move(Vector3 delta)
{
    position.x += delta.x;
    position.y += delta.y;
    position.z += delta.z;
    needUpdateView = true;
}

void View::MoveForward(Vector3 delta)
{
    position += glm::rotate(orientation, glm::vec3(delta.x, delta.y, delta.z));
    needUpdateView = true;
}

void View::SetRotationZ(float roll)
{
    // Распаковываем текущий yaw/pitch/roll из кватерниона
    glm::vec3 euler = glm::eulerAngles(orientation);

    // euler.x — pitch, euler.y — yaw, euler.z — roll
    float pitch = euler.x;
    float yaw = euler.y;

    // Создаём новый кватернион: сохраняем X и Y, заменяем Z
    glm::quat yawQ = glm::angleAxis(yaw, glm::vec3(0, 1, 0));
    glm::quat pitchQ = glm::angleAxis(pitch, glm::vec3(1, 0, 0));
    glm::quat rollQ = glm::angleAxis(roll, glm::vec3(0, 0, 1));

    // Комбинируем вращения в том же порядке, что и раньше (yaw * pitch * roll)
    orientation = yawQ * pitchQ * rollQ;

    needUpdateView = true;
}

void View::SetRotation(Vector3 angle)
{
    float pitch = angle.x;

    constexpr float limit = glm::radians(89.0f);
    if (pitch > limit) pitch = limit;
    if (pitch < -limit) pitch = -limit;

    glm::quat yawQ = glm::angleAxis(angle.y, glm::vec3(0, 1, 0));
    glm::quat pitchQ = glm::angleAxis(pitch, glm::vec3(1, 0, 0));

    orientation = yawQ * pitchQ;

    needUpdateView = true;
}

void View::AddRotationZ(float roll)
{
    glm::quat rollQ = glm::angleAxis(roll, glm::vec3(0, 0, 1));

    orientation = rollQ * orientation;

    needUpdateView = true;
}

void View::AddRotation(Vector3 angle)
{
    static float yaw{ 0.f };
    yaw += angle.y;
    static float pitch{ 0.f };
    pitch += angle.x;

    constexpr float limit = glm::radians(89.0f);
    if (pitch > limit) pitch = limit;
    if (pitch < -limit) pitch = -limit;

    glm::quat yawQ = glm::angleAxis(yaw, glm::vec3(0, 1, 0));
    glm::quat pitchQ = glm::angleAxis(pitch, glm::vec3(1, 0, 0));

    orientation = yawQ * pitchQ;

    needUpdateView = true;
}

void View::SetAspectRatio(float ar)
{
    aspect = ar;
    needUpdateProj = true;
}

void View::SetHeight(float h)
{
    height = h;
    needUpdateProj = (type == Type::Orthographic);
}

void View::SetScale(float s)
{
    scale = s;
    needUpdateProj = true;
}

void View::SetFOV(float fov)
{
    this->fov = fov;
    needUpdateProj = (type == Type::Perspective);
}

void View::SetType(Type type)
{
    if (this->type != type) needUpdateProj = true;
    this->type = type;
}

void View::SetDimension(Dimension dim)
{
    if (this->dimension != dim) needUpdateView = true;
    this->dimension = dim;
}

Vector2 View::GetPosition2D() const
{
    return Vector2(position.x, position.y);
}

Vector3 View::GetPosition() const
{
    return Vector3(position.x, position.y, position.z);
}

glm::vec2 View::GetGlmPosition2D() const
{
    return glm::vec2(position);
}

glm::vec3 View::GetGlmPosition() const
{
    return position;
}

float View::GetRotationZ() const
{
    return orientation.z;
}

glm::quat View::GetGlmQuaternion() const
{
    return orientation;
}

float View::GetHeight() const
{
    return height;
}

float View::GetWidth() const
{
    return aspect * height;
}

Vector2 View::GetSize() const
{
    return { aspect * height , height };
}

float View::GetAspectRatio() const
{
    return aspect;
}

float View::GetScale() const
{
    return scale;
}

float View::GetFOV() const
{
    return fov;
}

View::Type View::GetType() const
{
    return type;
}

View::Dimension View::GetDimension() const
{
    return dimension;
}

const glm::mat4& View::GetProjectionMatrix() const
{
    if (needUpdateProj) UpdateProjection();
    return projectionMatrix;
}

const glm::mat4& View::GetViewMatrix() const
{
    if (needUpdateView) UpdateView();
    return viewMatrix;
}

void View::UpdateProjection() const
{
    needUpdateProj = false;

    switch (type)
    {
    case View::Orthographic:
    {
        float effectiveHalfHeight = (height * 0.5f) / scale;
        float effectiveHalfWidth = effectiveHalfHeight * aspect;
        projectionMatrix = glm::ortho(-effectiveHalfWidth, effectiveHalfWidth,
            -effectiveHalfHeight, effectiveHalfHeight,
            10000.0f, -10000.0f);
    }
        break;
    case View::Perspective:
    {
        projectionMatrix = glm::perspectiveLH(glm::radians(60.0f), aspect, 0.1f, 999999.f);
    }
        break;
    default:
    {
        projectionMatrix = glm::mat4(1);
    }
        break;
    }
    
}

void View::UpdateView() const
{
    needUpdateView = false;
    
    switch (type)
    {
    case View::Orthographic:
    {
        switch (dimension)
        {
        case View::_2D:
        {
            viewMatrix = glm::translate(glm::mat4(1), -position);
            viewMatrix = glm::rotate(viewMatrix, glm::eulerAngles(orientation).z, glm::vec3(0.f, 0.f, 1.f));
        }
            break;
        case View::_3D:
        {
            viewMatrix = glm::mat4_cast(glm::conjugate(orientation));
            viewMatrix = glm::translate(viewMatrix, -position);
        }
            break;
        default:
            break;
        }
        
    }
    break;
    case View::Perspective:
    {
        switch (dimension)
        {
        case View::_2D:
        {
            float z = glm::eulerAngles(orientation).z;
            glm::quat rot = glm::angleAxis(z, glm::vec3(0.0f, 0.0f, 1.0f));
            
            auto up = glm::rotate(orientation, glm::vec3(0, 1, 0));
            viewMatrix = glm::lookAtLH(position, position + glm::vec3(0, 0, 1), rot * glm::vec3(0, 1, 0));
        }
        break;
        case View::_3D:
        {
            auto front = glm::rotate(orientation, glm::vec3(0, 0, 1));
            auto up = glm::rotate(orientation, glm::vec3(0, 1, 0));
            viewMatrix = glm::lookAtLH(position, position + front, up);
        }
        break;
        default:
            break;
        }
    }
    break;
    default:
    {
        viewMatrix = glm::mat4(1);
    }
        break;
    }

    
}

glm::vec2 View::ScreenToWorld(const Vector2& screenPoint) const {
    return glm::inverse(projectionMatrix * viewMatrix) * glm::vec4(screenPoint.x, screenPoint.y, 0.0f, 1.0f);
}

void View::ZoomToPoint(float newScale, const Vector2& screenPoint) {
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