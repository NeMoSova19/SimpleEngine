#include <Engine/FileManager/FileManager.hpp>
#include <Editor/Components/EditorCamera.hpp>
#include <Engine/Graphics/Vertex2D.hpp>
#include <Engine/Graphics/Vertex3D.hpp>
#include <Engine/Core/Draft.hpp>
#include <cmath>
#include <numbers>

const std::deque<Draft::Frame> Draft::Iterate() const {
    return frameQueue._Get_container();
}

void Draft::SetColor(RGBA color) {
    this->color = color;
}

void Draft::DrawCube(Vector3 center, Vector3 size)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va3d = std::make_shared<Vertex3DArray>(8, PrimitiveType::Triangles);

    for (int i = 0; i < 8; i++) {
        (*frame.va3d)[i].r = color.r;
        (*frame.va3d)[i].g = color.g;
        (*frame.va3d)[i].b = color.b;
        (*frame.va3d)[i].a = color.a;
    }

    (*frame.va3d)[0].position = { 1.f, 1.f, 1.f };
    (*frame.va3d)[1].position = { 1.f, 1.f, -1.f };
    (*frame.va3d)[2].position = { 1.f, -1.f, -1.f };
    (*frame.va3d)[3].position = { 1.f, -1.f, 1.f };
    (*frame.va3d)[4].position = { -1.f, 1.f, 1.f };
    (*frame.va3d)[5].position = { -1.f, 1.f, -1.f };
    (*frame.va3d)[7].position = { -1.f, -1.f, 1.f };
    (*frame.va3d)[6].position = { -1.f, -1.f, -1.f };

    frame.va3d->SetIndices(
        {
            0, 1, 2,
            2, 3, 0,

            4, 5, 6,
            6, 7, 4,
            
            0, 1, 5,
            5, 4, 1,

            3, 2, 6,
            6, 7, 3,

            1, 2, 6,
            6, 5, 1,

            0, 3, 7,
            7, 4, 0
        }
        );

    frame.va3d->Update();
    frame.va3d->UpdateIndices();

    frame.position = center;
    frame.scale = size / 2;
}

void Draft::DrawPlane(Vector3 center, Vector2 size, Vector3 normal)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va3d = std::make_shared<Vertex3DArray>(4, PrimitiveType::Triangles);

    for (int i = 0; i < 4; i++) {
        (*frame.va3d)[i].r = color.r;
        (*frame.va3d)[i].g = color.g;
        (*frame.va3d)[i].b = color.b;
        (*frame.va3d)[i].a = color.a;
    }

    normal.SetNormalize();

    Vector3 perpend = Vector3(normal.y, -normal.z, -normal.x);// normal.Perpendicular();
    Vector3 perpend2 = normal.CrossProduct(perpend);

    (*frame.va3d)[0].position = perpend;
    (*frame.va3d)[1].position = perpend2;
    (*frame.va3d)[2].position = perpend.Inverse();
    (*frame.va3d)[3].position = perpend2.Inverse();

    frame.va3d->SetIndices(
        {
            0, 1, 2,
            2, 3, 0,
        }
    );

    frame.va3d->Update();
    frame.va3d->UpdateIndices();

    frame.position = center;
    frame.scale = size / 2;
}

void Draft::DrawRect(Vector2 center, Vector2 size) {
    DrawRect(center.x - size.x / 2, center.y - size.y / 2, center.x + size.x / 2, center.y + size.y / 2);
}

void Draft::DrawRect(float left, float top, float right, float bottom) {
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va = std::make_shared<Vertex2DArray>(4, PrimitiveType::TriangleFan);

    for (int i = 0; i < 4; i++) {
        (*frame.va)[i].color = color;
    }

    (*frame.va)[0].position = { left, top };
    (*frame.va)[1].position = { right, top };
    (*frame.va)[2].position = { right, bottom };
    (*frame.va)[3].position = { left, bottom };

    frame.va->Update();
}

void Draft::DrawCubeFrame(Vector3 center, Vector3 size)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va3d = std::make_shared<Vertex3DArray>(8, PrimitiveType::Lines);

    for (int i = 0; i < 8; i++) {
        (*frame.va3d)[i].r = color.r;
        (*frame.va3d)[i].g = color.g;
        (*frame.va3d)[i].b = color.b;
        (*frame.va3d)[i].a = color.a;
    }
    
    (*frame.va3d)[0].position = { 1.f, 1.f, 1.f };
    (*frame.va3d)[1].position = { 1.f, 1.f, -1.f };
    (*frame.va3d)[2].position = { 1.f, -1.f, 1.f };
    (*frame.va3d)[3].position = { 1.f, -1.f, -1.f };
    (*frame.va3d)[4].position = { -1.f, 1.f, 1.f };
    (*frame.va3d)[5].position = { -1.f, 1.f, -1.f };
    (*frame.va3d)[6].position = { -1.f, -1.f, 1.f };
    (*frame.va3d)[7].position = { -1.f, -1.f, -1.f };

    frame.va3d->SetIndices(
        {
            0, 1,
            0, 2,
            0, 4,

            7, 6,
            7, 5,
            7, 3,
            
            1, 3,
            1, 5,
            
            2, 3,
            2, 6,
            
            4, 5,
            4, 6,
        }
        );

    frame.va3d->Update();
    frame.va3d->UpdateIndices();

    frame.position = center;
    frame.scale = size/2;
}

void Draft::DrawLine(Vector3 start, Vector3 end, float thickness)
{
    if (thickness <= 1.f) {

        frameQueue.push(Frame());
        Frame& frame = frameQueue.back();

        frame.va3d = std::make_shared<Vertex3DArray>(2, PrimitiveType::Lines);

        (*frame.va3d)[0].position = start;
        (*frame.va3d)[1].position = end;
        (*frame.va3d)[0].r = color.r; (*frame.va3d)[0].g = color.g; (*frame.va3d)[0].b = color.b; (*frame.va3d)[0].a = color.a;
        (*frame.va3d)[1].r = color.r; (*frame.va3d)[1].g = color.g; (*frame.va3d)[1].b = color.b; (*frame.va3d)[1].a = color.a;

        frame.va3d->Update();

        return;
    }


    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va3d = std::make_shared<Vertex3DArray>(8, PrimitiveType::Lines);

    for (int i = 0; i < 8; i++) {
        (*frame.va3d)[i].r = color.r;
        (*frame.va3d)[i].g = color.g;
        (*frame.va3d)[i].b = color.b;
        (*frame.va3d)[i].a = color.a;
    }

    float length = (end - start).Length();
    float t = thickness / 2.f;

    (*frame.va3d)[0].position = { 0.f, t, t };
    (*frame.va3d)[1].position = { 0.f, t, -t };
    (*frame.va3d)[2].position = { 0.f, -t, t };
    (*frame.va3d)[3].position = { 0.f, -t, -t };

    (*frame.va3d)[4].position = { length, t, t };
    (*frame.va3d)[5].position = { length, t, -t };
    (*frame.va3d)[6].position = { length, -t, t };
    (*frame.va3d)[7].position = { length, -t, -t };

    frame.va3d->SetIndices(
        {
            0, 1,
            0, 2,
            0, 4,

            7, 6,
            7, 5,
            7, 3,

            1, 3,
            1, 5,

            2, 3,
            2, 6,

            4, 5,
            4, 6,
        }
        );

    frame.va3d->Update();
    frame.va3d->UpdateIndices();

    Vector3 dir = (end - start).Normalize();

    // Вычисляем Yaw (вращение вокруг оси Y)
    float yaw = atan2f(dir.z, dir.x);

    // Вычисляем Pitch (вращение вверх-вниз вокруг оси Z)
    float pitch = -asinf(dir.y);

    // Roll нам не нужен (если не хочешь накручивать по X оси толщины)
    float roll = 0.0f;

    frame.position = start;
    frame.rotation = { pitch, yaw, roll }; // XYZ: Pitch, Yaw, Roll
}

void Draft::DrawLine(Vector3 start, float length, Vector3 rot, float thickness)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va3d = std::make_shared<Vertex3DArray>(8, PrimitiveType::Lines);

    for (int i = 0; i < 8; i++) {
        (*frame.va3d)[i].r = color.r;
        (*frame.va3d)[i].g = color.g;
        (*frame.va3d)[i].b = color.b;
        (*frame.va3d)[i].a = color.a;
    }

    float t = thickness / 2.f;

    (*frame.va3d)[0].position = { 0.f, t, t };
    (*frame.va3d)[1].position = { 0.f, t, -t };
    (*frame.va3d)[2].position = { 0.f, -t, t };
    (*frame.va3d)[3].position = { 0.f, -t, -t };

    (*frame.va3d)[4].position = { length, t, t };
    (*frame.va3d)[5].position = { length, t, -t };
    (*frame.va3d)[6].position = { length, -t, t };
    (*frame.va3d)[7].position = { length, -t, -t };

    frame.va3d->SetIndices(
        {
            0, 1,
            0, 2,
            0, 4,

            7, 6,
            7, 5,
            7, 3,

            1, 3,
            1, 5,

            2, 3,
            2, 6,

            4, 5,
            4, 6,
        }
        );

    frame.va3d->Update();
    frame.va3d->UpdateIndices();

    constexpr float M_PI = 3.14159265f;

    // В градусы
    auto pitch = rot.x / 180.0f * M_PI;
    auto yaw = rot.y / 180.0f * M_PI;
    auto roll = rot.z / 180.0f * M_PI;

    frame.position = start;
    frame.rotation = { pitch, yaw, roll }; // XYZ: Pitch, Yaw, Roll
}

void Draft::DrawRectFrame(Vector2 center, Vector2 size) {
    DrawRectFrame(center.x - size.x / 2, center.y - size.y / 2, center.x + size.x / 2, center.y + size.y / 2);
}

void Draft::DrawRectFrameEx(Vector2 center, Vector2 size)
{
    DrawRectFrameEx(center.x - size.x / 2, center.y - size.y / 2, center.x + size.x / 2, center.y + size.y / 2);
}

void Draft::DrawRectFrame(float left, float top, float right, float bottom) {
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va = std::make_shared<Vertex2DArray>(4, PrimitiveType::LineLoop);

    for (int i = 0; i < 4; i++) {
        (*frame.va)[i].color = color;
    }

    (*frame.va)[0].position = { left, top };
    (*frame.va)[1].position = { right, top };
    (*frame.va)[2].position = { right, bottom };
    (*frame.va)[3].position = { left, bottom };

    frame.va->Update();
}

void Draft::DrawRectFrameEx(float left, float top, float right, float bottom)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va = std::make_shared<Vertex2DArray>(8, PrimitiveType::LineStrip);

    for (int i = 0; i < 8; i++) {
        (*frame.va)[i].color = color;
    }

    (*frame.va)[0].position = { left, top };
    (*frame.va)[1].position = { right, top };
    (*frame.va)[2].position = { right, bottom };
    (*frame.va)[3].position = { left, bottom };
    (*frame.va)[4].position = { left, top };

    (*frame.va)[5].position = { right, (top + bottom) / 2 };
    (*frame.va)[6].position = { left, (top + bottom) / 2 };
    (*frame.va)[7].position = { right, bottom };

    frame.va->Update();
}

void Draft::DrawCircle(Vector2 center, float radius, size_t count) {
    DrawEllipse(center, radius, radius, count);
}

void Draft::DrawEllipse(Vector2 center, float r_x, float r_y, size_t count) {
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va = std::make_shared<Vertex2DArray>(count + 1, PrimitiveType::TriangleFan);

    float part = 2* std::numbers::pi_v<float> / count;

    for (size_t i = 0; i < count; i++) {
        float angle = i * part;
        float x = center.x + r_x * std::cos(angle);
        float y = center.y + r_y * std::sin(angle);
        (*frame.va)[i].position = { x, y };
        (*frame.va)[i].color = color;
    }

    (*frame.va)[count] = (*frame.va)[0];

    frame.va->Update();
}

void Draft::DrawCapsule(Vector2 center, Vector2 size)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va = std::make_shared<Vertex2DArray>(35, PrimitiveType::TriangleFan);
    frame.position = center;

    float part = std::numbers::pi_v<float> / 16;
    float p_2 = std::numbers::pi_v<float> / 2;
    float r = std::min(size.x, size.y) / 2;
    Vector2 delta = (size.x > size.y ? Vector2(size.x - size.y, 0) : Vector2(0, size.y - size.x));
    delta /= 2;
    
    float start = (size.x > size.y ? -p_2 : 0);
    float x{ 0 }, y{ 0 };
    size_t j = 0;

    for (size_t i = 0; i < 17; i++) {
        float angle = start + i * part;
        
        x = delta.x + r * std::cos(angle);
        y = delta.y + r * std::sin(angle);
        (*frame.va)[j].position = { x, y };
        (*frame.va)[j].color = color;
        j++;
    }

    for (size_t i = 16; i < 33; i++) {
        float angle = start + i * part;

        x = -delta.x + r * std::cos(angle);
        y = -delta.y + r * std::sin(angle);
        (*frame.va)[j].position = { x, y };
        (*frame.va)[j].color = color;
        j++;
    }

    (*frame.va)[34] = (*frame.va)[0];

    frame.va->Update();
}

void Draft::DrawLine(Vector2 start, Vector2 end) {
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va = std::make_shared<Vertex2DArray>(2, PrimitiveType::Lines);

    (*frame.va)[0].position = { start.x, start.y };
    (*frame.va)[0].color = color;
    (*frame.va)[1].position = { end.x, end.y };
    (*frame.va)[1].color = color;

    frame.va->Update();
}

void Draft::DrawRay(Vector2 start, Vector2 direction, float length) {
    Vector2 end = { start.x + direction.x * length, start.y + direction.y * length };
    DrawLine(start, end);
}

void Draft::DrawParticles(std::vector<Vector2> const& points)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va = std::make_shared<Vertex2DArray>(points.size(), PrimitiveType::Points);

    for (size_t i = 0; i < points.size(); i++)
    {
        (*frame.va)[i].position = points[i];
        (*frame.va)[i].color = color;
    }

    frame.va->Update();
}

Draft::Frame& Draft::GetRawFrame()
{
    frameQueue.push(Frame());
    return frameQueue.back();
}

void Draft::DrawCircleFrame(Vector2 center, float radius, size_t count)
{
    DrawEllipseFrame(center, radius, radius, count);
}

void Draft::DrawEllipseFrame(Vector2 center, float r_x, float r_y, size_t count)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va = std::make_shared<Vertex2DArray>(count + 1, PrimitiveType::LineStrip);
    frame.position = center;

    float part = 2 * std::numbers::pi_v<float> / count;

    for (size_t i = 0; i < count; i++) {
        float angle = i * part;
        float x = r_x * std::cos(angle);
        float y = r_y * std::sin(angle);
        (*frame.va)[i].position = { x, y };
        (*frame.va)[i].color = color;
    }

    (*frame.va)[count] = (*frame.va)[0];

    frame.va->Update();
}

void Draft::DrawCapsuleFrame(Vector2 center, Vector2 size)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va = std::make_shared<Vertex2DArray>(35, PrimitiveType::LineStrip);
    frame.position = center;

    float part = std::numbers::pi_v<float> / 16;
    float p_2 = std::numbers::pi_v<float> / 2;
    float r = std::min(size.x, size.y) / 2;
    Vector2 delta = (size.x > size.y ? Vector2(size.x - size.y, 0) : Vector2(0, size.y - size.x));
    delta /= 2;

    float start = (size.x > size.y ? -p_2 : 0);
    float x{ 0 }, y{ 0 };
    size_t j = 0;

    for (size_t i = 0; i < 17; i++) {
        float angle = start + i * part;

        x = delta.x + r * std::cos(angle);
        y = delta.y + r * std::sin(angle);
        (*frame.va)[j].position = { x, y };
        (*frame.va)[j].color = color;
        j++;
    }

    for (size_t i = 16; i < 33; i++) {
        float angle = start + i * part;

        x = -delta.x + r * std::cos(angle);
        y = -delta.y + r * std::sin(angle);
        (*frame.va)[j].position = { x, y };
        (*frame.va)[j].color = color;
        j++;
    }

    (*frame.va)[34] = (*frame.va)[0];

    frame.va->Update();
}

std::shared_ptr<GPUTexture> GetIconByType(Draft::IconType type) {
    switch (type)
    {
    case Draft::IconType::Text:
    {
        static std::shared_ptr<GPUTexture> tex = GPUTexture::LoadFromFile(ResourceManager::EnginePath / "Textures" / "IconText.png");
        return tex;
    }
    case Draft::IconType::Camera:
    {
        static std::shared_ptr<GPUTexture> tex = GPUTexture::LoadFromFile(ResourceManager::EnginePath / "Textures" / "IconCamera.png");
        return tex;
    }
    case Draft::IconType::AudioEmitter:
    {
        static std::shared_ptr<GPUTexture> tex = GPUTexture::LoadFromFile(ResourceManager::EnginePath / "Textures" / "IconAudioEmitter.png");
        return tex;
    }
    case Draft::IconType::AudioListener:
    {
        static std::shared_ptr<GPUTexture> tex = GPUTexture::LoadFromFile(ResourceManager::EnginePath / "Textures" / "IconAudioListener.png");
        return tex;
    }
    case Draft::IconType::Light:
    {
        static std::shared_ptr<GPUTexture> tex = GPUTexture::LoadFromFile(ResourceManager::EnginePath / "Textures" / "IconLight.png");
        return tex;
    }
    case Draft::IconType::Other:
    {
        static std::shared_ptr<GPUTexture> tex = GPUTexture::LoadFromFile(ResourceManager::EnginePath / "Textures" / "IconOther.png");
        return tex;
    }
    }
    return nullptr;
}

void Draft::DrawIcon(IconType type, Vector2 position)
{
    auto texture = GetIconByType(type);

    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va = std::make_shared<Vertex2DArray>(4, PrimitiveType::TriangleFan);
    frame.texture = texture;

    float k = 1.f;

    auto cam = EditorCamera::GetActiveCamera();
    if (cam) {
        k = cam->GetView().GetScale();
    }

    auto p = position;
    auto s = Vector2(texture->GetSize()) * (1.5f / k);
    p -= s / 2;

    (*frame.va)[0].position = { p.x, p.y };
    (*frame.va)[1].position = { p.x + s.x, p.y };
    (*frame.va)[2].position = { p.x + s.x, p.y + s.y };
    (*frame.va)[3].position = { p.x, p.y + s.y };

    (*frame.va)[0].uv = { 0, 0 };
    (*frame.va)[1].uv = { 1, 0 };
    (*frame.va)[2].uv = { 1, 1 };
    (*frame.va)[3].uv = { 0, 1 };

    frame.va->Update();
}

void Draft::DrawIcon(IconType type, Vector3 position)
{
    auto texture = GetIconByType(type);

    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va3d = std::make_shared<Vertex3DArray>(4, PrimitiveType::TriangleFan);
    frame.texture = texture;

    float k = 1.f;

    auto cam = EditorCamera::GetActiveCamera();
    if (cam) {
        k = cam->GetView().GetScale();
    }

    frame.position = position;
    auto s = Vector2(texture->GetSize()) * (1.5f / k) / 2.f;
    //p -= Vector3(s / 2);

    (*frame.va3d)[0].position = { -s.x, -s.y, 0 };
    (*frame.va3d)[1].position = {  s.x, -s.y, 0 };
    (*frame.va3d)[2].position = {  s.x,  s.y, 0 };
    (*frame.va3d)[3].position = { -s.x,  s.y, 0 };

    (*frame.va3d)[0].uv = { 0, 0 };
    (*frame.va3d)[1].uv = { 1, 0 };
    (*frame.va3d)[2].uv = { 1, 1 };
    (*frame.va3d)[3].uv = { 0, 1 };

    frame.va3d->Update();
    frame.lookAtCamera = true;
}

void Draft::DrawTexture(std::shared_ptr<GPUTexture> texture, Vector2 position, Vector2 size) {
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va = std::make_shared<Vertex2DArray>(4, PrimitiveType::TriangleFan);
    frame.texture = texture;

    (*frame.va)[0].position = { position.x, position.y };
    (*frame.va)[1].position = { position.x + size.x, position.y };
    (*frame.va)[2].position = { position.x + size.x, position.y + size.y };
    (*frame.va)[3].position = { position.x, position.y + size.y };

    (*frame.va)[0].uv = { 0, 0 };
    (*frame.va)[1].uv = { 1, 0 };
    (*frame.va)[2].uv = { 1, 1 };
    (*frame.va)[3].uv = { 0, 1 };

    frame.va->Update();
}
