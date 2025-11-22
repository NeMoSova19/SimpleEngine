#include <Engine/Window/View2D.hpp>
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
    position = glm::vec3(pos.x, pos.y, pos.z);
    needUpdateView = true;
}

void View3D::Move(Vector3 dir)
{
    position += glm::rotate(orientation, glm::vec3(dir.x, dir.y, dir.z));
    needUpdateView = true;
}

void View3D::AddRotation(Vector3 angle)
{
    // накапливаем yaw/pitch
    yaw += angle.y;
    pitch += angle.x;

    // ограничиваем pitch (FPS-камера)
    constexpr float limit = glm::radians(89.0f);
    if (pitch > limit) pitch = limit;
    if (pitch < -limit) pitch = -limit;

    glm::quat yawQ = glm::angleAxis(yaw, glm::vec3(0, 1, 0));
    glm::quat pitchQ = glm::angleAxis(pitch, glm::vec3(1, 0, 0));

    orientation = yawQ * pitchQ;

    needUpdateView = true;
    UpdateVectors();
}

void View3D::SetRotation(Vector3 angle)
{
    yaw = angle.y;
    pitch = angle.x;

    constexpr float limit = glm::radians(89.0f);
    if (pitch > limit) pitch = limit;
    if (pitch < -limit) pitch = -limit;

    glm::quat yawQ = glm::angleAxis(yaw, glm::vec3(0, 1, 0));
    glm::quat pitchQ = glm::angleAxis(pitch, glm::vec3(1, 0, 0));

    orientation = yawQ * pitchQ;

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

void View3D::LookAt(Vector3 target)
{
}

Vector3 View3D::GetPosition() const
{
    return Vector3(position.x, position.y, position.z);
}

glm::vec3 View3D::GetGlmPosition() const
{
    return position;
}

glm::quat View3D::GetGlmQuaternion() const
{
    return orientation;
}

glm::mat4 View3D::GetGlmRotation() const
{
    return glm::mat4_cast(orientation);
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

void View3D::CopyFromView2D(View2D const& view)
{
    position.x = view.position.x;
    position.y = view.position.y;
    needUpdateView = true;
}

void View3D::UpdateProjection() const
{
    needUpdateProj = false;

    projectionMatrix = glm::perspectiveLH(glm::radians(60.0f), ar, 0.1f, 999999.f);
    //projectionMatrix = glm::ortho(0.0f, fov * ar, fov, 0.0f, near, -999999.f);;

    //if (perspective) {
        //projectionMatrix = glm::infinitePerspective(fov * zoom, ar, near);
    //    return;
    //}
    //else if (flipped) {
    //    projectionMatrix = glm::ortho(0.0f, fov * ar, fov, 0.0f, near, far);
    //    return;
    //}
    //else {
    //    projectionMatrix = glm::ortho(0.0f, fov * ar, 0.0f, fov, near, far);
    //    return;
    //}
}

void View3D::UpdateView() const
{
    needUpdateView = false;
    
    //viewMatrix = glm::translate(glm::mat4(1.f), position);
    viewMatrix = glm::lookAtLH(position, position + front, up);

    //if (perspective) {
    //    viewMatrix = glm::lookAtLH(position, position + front, up);
    //    return;
    //}
    //else {
    //    viewMatrix = glm::lookAtLH(position, position + front, up);
    //    return;
    //}

    //needUpdateView = false;
    //
    //// Реализация левостороннего lookAt вручную
    //glm::vec3 r = right;//glm::vec3(-1, 0, 0);
    //glm::vec3 u = up;//glm::vec3(0, 1, 0);
    //glm::vec3 d = front;//glm::vec3(0, 0, 1);
    //
    //viewMatrix = glm::mat4(1.0f);
    //auto posMatrix = glm::mat4(1.0f);
    //viewMatrix[0][0] = r.x; viewMatrix[0][1] = u.x; viewMatrix[0][2] = d.x;
    //viewMatrix[1][0] = r.y; viewMatrix[1][1] = u.y; viewMatrix[1][2] = d.y;
    //viewMatrix[2][0] = r.z; viewMatrix[2][1] = u.z; viewMatrix[2][2] = d.z;
    //
    //posMatrix[3][0] = -position.x;
    //posMatrix[3][1] = -position.y;
    //posMatrix[3][2] = -position.z;
    //
    //viewMatrix = viewMatrix * posMatrix;
}


void View3D::UpdateVectors() {
    front = glm::rotate(orientation, glm::vec3(0, 0, 1));
    right = glm::rotate(orientation, glm::vec3(1, 0, 0));
    up    = glm::rotate(orientation, glm::vec3(0, 1, 0));

    dir = glm::vec3(front.x, 0, front.z);
    float len = glm::length(dir);
    if (len > 0.0f) {
        dir /= len;
    }
}


//glm::vec2 View3D::ScreenToWorld(const Vector2& screenPoint) const {
//    return glm::inverse(projectionMatrix * viewMatrix) * glm::vec4(screenPoint.x, screenPoint.y, 0.0f, 1.0f);
//}