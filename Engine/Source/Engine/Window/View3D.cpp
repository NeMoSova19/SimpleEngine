#include <Engine/Window/View3D.hpp>
#include <time.h>
#include <cmath>
#include <glm/ext.hpp>

const float near{ 0.05f };
const float far{ 100.f };
const bool perspective{ true };
const bool flipped{ false };

View3D::View3D()
{
    UpdateVectors();
}

void View3D::SetPosition(Vector3 pos)
{
    position.x = pos.x;
    position.y = pos.y;
    position.z = pos.z;
    needUpdateView = true;
}

void View3D::Move(Vector3 dir)
{
    position += glm::vec3(rotation * glm::vec4(dir.x, dir.y, dir.z, 1));
    needUpdateView = true;
}

void View3D::AddRotation(Vector3 angle)
{
    rotation = glm::rotate(rotation, angle.y, glm::vec3(0, 1, 0));
    rotation = glm::rotate(rotation, angle.x, glm::vec3(1, 0, 0));
    rotation = glm::rotate(rotation, angle.z, glm::vec3(0, 0, 1));
    needUpdateView = true;
    UpdateVectors();
}

void View3D::SetRotation(Vector3 angle)
{
    rotation = glm::rotate(glm::mat4(1.f), angle.y, glm::vec3(0, 1, 0));
    rotation = glm::rotate(rotation, angle.x, glm::vec3(1, 0, 0));
    rotation = glm::rotate(rotation, angle.z, glm::vec3(0, 0, 1));
    needUpdateView = true;
    UpdateVectors();
}

void View3D::SetAspectRatio(float aspect)
{
    ar = aspect;
    needUpdateProj = true;
}

void View3D::SetFOV(float fov)
{
    this->fov = fov;
    needUpdateProj = true;
}

Vector3 View3D::GetPosition() const
{
    return Vector3(position.x, position.y, position.z);
}

glm::vec3 View3D::GetGlmPosition() const
{
    return position;
}

glm::mat4 View3D::GetGlmRotation() const
{
    return rotation;
}

//Vector3 View3D::GetRotation() const
//{
//    return Vector3();
//}

float View3D::GetAspectRatio() const
{
    return ar;
}

float View3D::GetFOV() const
{
    return fov;
}

const glm::mat4& View3D::GetProjectionMatrix() const
{
    if (needUpdateProj) UpdateProjection();
    return projectionMatrix;
}

const glm::mat4& View3D::GetViewMatrix() const
{
    if (needUpdateView) UpdateView();
    return viewMatrix;
}

void View3D::UpdateProjection() const
{
    needUpdateProj = false;

    if (perspective) {
        projectionMatrix = glm::infinitePerspective(fov * zoom, ar, near);
        return;
    }
    else if (flipped) {
        projectionMatrix = glm::ortho(0.0f, fov * ar, fov, 0.0f, near, far);
        return;
    }
    else {
        projectionMatrix = glm::ortho(0.0f, fov * ar, 0.0f, fov, near, far);
        return;
    }
}

void View3D::UpdateView() const
{
    needUpdateView = false;
    
    if (perspective) {
        viewMatrix = glm::lookAt(position, position + front, up);
        return;
    }
    else {
        viewMatrix = glm::lookAt(position, position + front, up);
        return;
    }
}

//glm::vec2 View3D::ScreenToWorld(const Vector2& screenPoint) const {
//    return glm::inverse(projectionMatrix * viewMatrix) * glm::vec4(screenPoint.x, screenPoint.y, 0.0f, 1.0f);
//}

void View3D::UpdateVectors() {
    front = glm::vec3(rotation * glm::vec4(0, 0, 1, 1));
    right = glm::vec3(rotation * glm::vec4(1, 0, 0, 1));
    up = glm::vec3(rotation * glm::vec4(0, -1, 0, 1));
    dir = glm::vec3(rotation * glm::vec4(0, 0, 1, 1));
    dir.y = 0;
    float len = glm::length(dir);
    if (len > 0.0f) {
        dir.x /= len;
        dir.z /= len;
    }
}