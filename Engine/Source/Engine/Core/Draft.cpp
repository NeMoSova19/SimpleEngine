#include <Engine/FileManager/FileManager.hpp>
//#include <Editor/Components/EditorCamera.hpp>
#include <Engine/Graphics/Vertex2D.hpp>
#include <Engine/Graphics/Vertex3D.hpp>
#include <Engine/Core/Draft.hpp>
#include <Engine/Debug/Logger.hpp>
#include <cmath>
#include <numbers>

RGBA Draft::color{};

void Draft::InitFrameMap()
{
    auto vb1_pos = VertexBuffer<Vector3>::Create(VertexFormat::Position);
    auto vb1_col = VertexBuffer<RGBA>::Create(VertexFormat::Color);

    auto vb2_pos = VertexBuffer<Vector3>::Create(VertexFormat::Position);
    auto vb2_col = VertexBuffer<RGBA>::Create(VertexFormat::Color);

    auto vb3_pos = VertexBuffer<Vector3>::Create(VertexFormat::Position);
    auto vb3_col = VertexBuffer<RGBA>::Create(VertexFormat::Color);

    auto vb4_pos = VertexBuffer<Vector3>::Create(VertexFormat::Position);
    auto vb4_col = VertexBuffer<RGBA>::Create(VertexFormat::Color);

    ////////////////////////////////////////

    frameMap[PrimitiveType::Lines].vaa->SetPrimitiveType(PrimitiveType::Lines);
    frameMap[PrimitiveType::Points].vaa->SetPrimitiveType(PrimitiveType::Points);
    frameMap[PrimitiveType::Triangles].vaa->SetPrimitiveType(PrimitiveType::Triangles);
    frameMap[PrimitiveType::TriangleFan].vaa->SetPrimitiveType(PrimitiveType::TriangleFan);
    //frameMap[PrimitiveType::Lines].vaa->SetPrimitiveType(PrimitiveType::Lines);
    //frameMap[PrimitiveType::Lines].vaa->SetPrimitiveType(PrimitiveType::Lines);
    //frameMap[PrimitiveType::Lines].vaa->SetPrimitiveType(PrimitiveType::Lines);

    ////////////////////////////////////////

    frameMap[PrimitiveType::Lines].vaa->Add(vb1_pos);
    frameMap[PrimitiveType::Lines].vaa->Add(vb1_col);

    frameMap[PrimitiveType::Points].vaa->Add(vb2_pos);
    frameMap[PrimitiveType::Points].vaa->Add(vb2_col);
    
    frameMap[PrimitiveType::Triangles].vaa->Add(vb3_pos);
    frameMap[PrimitiveType::Triangles].vaa->Add(vb3_col);

    frameMap[PrimitiveType::TriangleFan].vaa->Add(vb4_pos);
    frameMap[PrimitiveType::TriangleFan].vaa->Add(vb4_col);
}

const std::deque<Draft::Frame> Draft::Iterate() const {
    return frameQueue._Get_container();
}

void Draft::SetColor(RGBA color_) {
    color = color_;
}

void Draft::DrawCube(Vector3 center, Vector3 size)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.vaa->SetPrimitiveType(PrimitiveType::Triangles);
    auto vb_pos = VertexBuffer<Vector3>::Create(VertexFormat::Position, 8);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, 8);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_col);

    for (int i = 0; i < 8; i++) {
        vb_col->Set(i, color);
    }

    vb_pos->Set(0, { 1.f, 1.f, 1.f });
    vb_pos->Set(1, { 1.f, 1.f, -1.f });
    vb_pos->Set(2, { 1.f, -1.f, -1.f });
    vb_pos->Set(3, { 1.f, -1.f, 1.f });
    vb_pos->Set(4, { -1.f, 1.f, 1.f });
    vb_pos->Set(5, { -1.f, 1.f, -1.f });
    vb_pos->Set(6, { -1.f, -1.f, -1.f });
    vb_pos->Set(7, { -1.f, -1.f, 1.f });

    frame.vaa->SetIndices(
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

    frame.position = center;
    frame.scale = size / 2;
}

void Draft::DrawPlane(Vector3 center, Vector2 size, Vector3 normal)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.vaa->SetPrimitiveType(PrimitiveType::Triangles);
    auto vb_pos = VertexBuffer<Vector3>::Create(VertexFormat::Position, 4);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, 4);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_col);

    for (int i = 0; i < 4; i++) {
        vb_col->Set(i, color);
    }

    normal.SetNormalize();

    Vector3 perpend = Vector3(normal.y, -normal.z, -normal.x);// normal.Perpendicular();
    Vector3 perpend2 = normal.CrossProduct(perpend);

    vb_pos->Set(0, perpend);
    vb_pos->Set(1, perpend2);
    vb_pos->Set(2, perpend.Inverse());
    vb_pos->Set(3, perpend2.Inverse());

    frame.vaa->SetIndices(
        {
            0, 1, 2,
            2, 3, 0,
        }
    );

    frame.position = center;
    frame.scale = size / 2;
}

void Draft::DrawRect(Vector3 center, Vector2 size)
{
    DrawRect(center.x - size.x / 2, center.y - size.y / 2, center.x + size.x / 2, center.y + size.y / 2, center.z);
}

void Draft::DrawRect(Vector2 center, Vector2 size) {
    DrawRect(center.x - size.x / 2, center.y - size.y / 2, center.x + size.x / 2, center.y + size.y / 2);
}

void Draft::DrawRect(float left, float top, float right, float bottom, float z) {
    Frame& frame = frameMap[PrimitiveType::TriangleFan];
    auto vb_pos = std::dynamic_pointer_cast<VertexBuffer<Vector3>>(frame.vaa->Get(VertexFormat::Position));
    auto vb_col = std::dynamic_pointer_cast<VertexBuffer<RGBA>>(frame.vaa->Get(VertexFormat::Color));
    uint32_t si = (uint32_t)vb_pos->Size();

    //frameQueue.push(Frame());
    //Frame& frame = frameQueue.back();
    //
    //frame.vaa->SetPrimitiveType(PrimitiveType::TriangleFan);
    //auto vb_pos = VertexBuffer<Vector2>::Create(VertexFormat::Position2D, 4);
    //auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, 4);
    //frame.vaa->Add(vb_pos);
    //frame.vaa->Add(vb_col);

    for (int i = 0; i < 4; i++) {
        vb_col->Append(color);
    }

    vb_pos->Append({ left, top, z });
    vb_pos->Append({ right, top, z });
    vb_pos->Append({ right, bottom, z });
    vb_pos->Append({ left, bottom, z });

    frame.vaa->AddIndices({ si + 0, si + 1, si + 2, si + 3 });
}

void Draft::DrawCubeFrame(Vector3 center, Vector3 size)
{
    Frame& frame = frameMap[PrimitiveType::Lines];
    auto vb_pos = std::dynamic_pointer_cast<VertexBuffer<Vector3>>(frame.vaa->Get(VertexFormat::Position));
    auto vb_col = std::dynamic_pointer_cast<VertexBuffer<RGBA>>(frame.vaa->Get(VertexFormat::Color));
    uint32_t si = (uint32_t)vb_pos->Size();

    for (int i = 0; i < 8; i++) {
        vb_col->Append(color);
    }

    vb_pos->Append(center + Vector3::MultiplyTermWise({ 1.f, 1.f, 1.f }, size/2));
    vb_pos->Append(center + Vector3::MultiplyTermWise({ 1.f, 1.f, -1.f }, size/2 ));
    vb_pos->Append(center + Vector3::MultiplyTermWise({ 1.f, -1.f, 1.f }, size/2 ));
    vb_pos->Append(center + Vector3::MultiplyTermWise({ 1.f, -1.f, -1.f }, size/2 ));
    vb_pos->Append(center + Vector3::MultiplyTermWise({ -1.f, 1.f, 1.f }, size/2 ));
    vb_pos->Append(center + Vector3::MultiplyTermWise({ -1.f, 1.f, -1.f }, size/2 ));
    vb_pos->Append(center + Vector3::MultiplyTermWise({ -1.f, -1.f, 1.f }, size/2 ));
    vb_pos->Append(center + Vector3::MultiplyTermWise({ -1.f, -1.f, -1.f }, size/2 ));

    frame.vaa->AddIndices
    (
        {
            si + 0, si + 1,
            si + 0, si + 2,
            si + 0, si + 4,

            si + 7, si + 6, 
            si + 7, si + 5,
            si + 7, si + 3,

            si + 1, si + 3,
            si + 1, si + 5,

            si + 2, si + 3,
            si + 2, si + 6,

            si + 4, si + 5,
            si + 4, si + 6,
        }
    );
}

void Draft::DrawLine(Vector3 start, Vector3 end, float thickness)
{
    if (thickness <= 1.f) 
    {
        Frame& frame = frameMap[PrimitiveType::Lines];
        auto vb_pos = std::dynamic_pointer_cast<VertexBuffer<Vector3>>(frame.vaa->Get(VertexFormat::Position));
        auto vb_col = std::dynamic_pointer_cast<VertexBuffer<RGBA>>(frame.vaa->Get(VertexFormat::Color));
        uint32_t si = (uint32_t)vb_pos->Size();

        vb_pos->Append(start);
        vb_pos->Append(end);
        vb_col->Append(color);
        vb_col->Append(color);
        frame.vaa->AddIndices({ si, si + 1 });
        return;
    }

    Logger::LogErrST("DrawLine with thickness != 1 currently not supported");

    //Frame& frame = frameMap[PrimitiveType::Lines];
    //auto vb_pos = std::dynamic_pointer_cast<VertexBuffer<Vector3>>(frame.vaa->Get(VertexFormat::Position));
    //auto vb_col = std::dynamic_pointer_cast<VertexBuffer<RGBA>>(frame.vaa->Get(VertexFormat::Color));
    //uint32_t si = (uint32_t)vb_pos->Size();
    //
    //for (int i = 0; i < 8; i++) {
    //    vb_col->Append(color);
    //}
    //
    //float length = (end - start).Length();
    //float t = thickness / 2.f;
    //
    //vb_pos->Append({ 0.f, t, t });
    //vb_pos->Append({ 0.f, t, -t });
    //vb_pos->Append({ 0.f, -t, t });
    //vb_pos->Append({ 0.f, -t, -t });
    //
    //vb_pos->Append({ length, t, t });
    //vb_pos->Append({ length, t, -t });
    //vb_pos->Append({ length, -t, t });
    //vb_pos->Append({ length, -t, -t });
    //
    //frame.vaa->SetIndices(
    //    {
    //        si + 0, si + 1,
    //        si + 0, si + 2,
    //        si + 0, si + 4,
    //
    //        si + 7, si + 6,
    //        si + 7, si + 5,
    //        si + 7, si + 3,
    //
    //        si + 1, si + 3,
    //        si + 1, si + 5,
    //
    //        si + 2, si + 3,
    //        si + 2, si + 6,
    //
    //        si + 4, si + 5,
    //        si + 4, si + 6,
    //    }
    //    );
    //
    //Vector3 dir = (end - start).Normalize();
    //
    //// Вычисляем Yaw (вращение вокруг оси Y)
    //float yaw = atan2f(dir.z, dir.x);
    //
    //// Вычисляем Pitch (вращение вверх-вниз вокруг оси Z)
    //float pitch = -asinf(dir.y);
    //
    //// Roll нам не нужен (если не хочешь накручивать по X оси толщины)
    //float roll = 0.0f;
    //
    //frame.position = start;
    //frame.rotation = { pitch, yaw, roll }; // XYZ: Pitch, Yaw, Roll
}

void Draft::DrawLine(Vector3 start, float length, Vector3 rot, float thickness)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.vaa->SetPrimitiveType(PrimitiveType::Lines);
    auto vb_pos = VertexBuffer<Vector3>::Create(VertexFormat::Position, 8);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, 8);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_col);

    for (int i = 0; i < 8; i++) {
        vb_col->Set(i, color);
    }

    float t = thickness / 2.f;

    vb_pos->Set(0, { 0.f, t, t });
    vb_pos->Set(1, { 0.f, t, -t });
    vb_pos->Set(2, { 0.f, -t, t });
    vb_pos->Set(3, { 0.f, -t, -t });

    vb_pos->Set(4, { length, t, t });
    vb_pos->Set(5, { length, t, -t });
    vb_pos->Set(6, { length, -t, t });
    vb_pos->Set(7, { length, -t, -t });

    frame.vaa->SetIndices(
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

    frame.vaa->SetPrimitiveType(PrimitiveType::LineLoop);
    auto vb_pos = VertexBuffer<Vector2>::Create(VertexFormat::Position2D, 4);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, 4);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_col);

    for (int i = 0; i < 4; i++) {
        vb_col->Set(i, color);
    }

    vb_pos->Set(0, { left, top });
    vb_pos->Set(1, { right, top });
    vb_pos->Set(2, { right, bottom });
    vb_pos->Set(3, { left, bottom });
}

void Draft::DrawRectFrameEx(float left, float top, float right, float bottom)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.vaa->SetPrimitiveType(PrimitiveType::LineStrip);
    auto vb_pos = VertexBuffer<Vector2>::Create(VertexFormat::Position2D, 8);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, 8);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_col);

    for (int i = 0; i < 8; i++) {
        vb_col->Set(i, color);
    }

    vb_pos->Set(0, { left, top });
    vb_pos->Set(1, { right, top });
    vb_pos->Set(2, { right, bottom });
    vb_pos->Set(3, { left, bottom });
    vb_pos->Set(4, { left, top });

    vb_pos->Set(5, { right, (top + bottom) / 2 });
    vb_pos->Set(6, { left, (top + bottom) / 2 });
    vb_pos->Set(7, { right, bottom });
}

void Draft::DrawCircle(Vector2 center, float radius, size_t count) {
    DrawEllipse(center, radius, radius, count);
}

void Draft::DrawEllipse(Vector2 center, float r_x, float r_y, size_t count) {
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.vaa->SetPrimitiveType(PrimitiveType::TriangleFan);
    auto vb_pos = VertexBuffer<Vector2>::Create(VertexFormat::Position2D, count+1);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, count+1);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_col);

    float part = 2* std::numbers::pi_v<float> / count;

    for (size_t i = 0; i < count; i++) {
        float angle = i * part;
        float x = center.x + r_x * std::cos(angle);
        float y = center.y + r_y * std::sin(angle);
        vb_pos->Set(i, { x, y });
        vb_col->Set(i, color);
    }

    vb_pos->Set(count, vb_pos->At(0));
    vb_col->Set(count, vb_col->At(0));
}

void Draft::DrawCapsule(Vector2 center, Vector2 size)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.vaa->SetPrimitiveType(PrimitiveType::TriangleFan);
    auto vb_pos = VertexBuffer<Vector2>::Create(VertexFormat::Position2D, 35);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, 35);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_col);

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
        vb_pos->Set(j, { x, y });
        vb_col->Set(j, color);
        j++;
    }

    for (size_t i = 16; i < 33; i++) {
        float angle = start + i * part;

        x = -delta.x + r * std::cos(angle);
        y = -delta.y + r * std::sin(angle);
        vb_pos->Set(j, { x, y });
        vb_col->Set(j, color);
        j++;
    }

    vb_pos->Set(34, vb_pos->At(0));
    vb_col->Set(34, vb_col->At(0));
}

void Draft::DrawSegmentZ(Vector3 center, float radius_external, float angle_start, float angle_end, float radius_internal, size_t count)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.vaa->SetPrimitiveType(PrimitiveType::TriangleStrip);
    auto vb_pos = VertexBuffer<Vector2>::Create(VertexFormat::Position2D, (count + 1) * 2);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, (count + 1) * 2);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_col);

    float segment_angle = (angle_end - angle_start) / 180.f * std::numbers::pi_v<float>;
    float part = segment_angle / count;
    angle_start = angle_start / 180.f * std::numbers::pi_v<float>;

    Vector2 nearPoint, farPoint;

    nearPoint = Vector3(std::cos(angle_start), std::sin(angle_start), 0.f) * radius_internal;
    farPoint = Vector3(std::cos(angle_start), std::sin(angle_start), 0.f) * radius_external;
    
    vb_pos->Set(0, farPoint);
    vb_pos->Set(1, nearPoint);
    vb_col->Set(0, color);
    vb_col->Set(1, color);

    for (size_t i = 1; i <= count; i++) {
        float angle = angle_start + i * part;

        nearPoint = Vector3(std::cos(angle), std::sin(angle), 0.f) * radius_internal;
        farPoint = Vector3(std::cos(angle), std::sin(angle), 0.f) * radius_external;

        vb_pos->Set(i * 2, farPoint); 
        vb_pos->Set(i * 2 + 1, nearPoint);
        vb_col->Set(i*2, color);
        vb_col->Set(i*2+1, color);
    }

    frame.position = center;
}

void Draft::DrawSegmentX(Vector3 center, float radius_external, float angle_start, float angle_end, float radius_internal, size_t count)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.vaa->SetPrimitiveType(PrimitiveType::TriangleStrip);
    auto vb_pos = VertexBuffer<Vector2>::Create(VertexFormat::Position2D, (count + 1) * 2);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, (count + 1) * 2);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_col);

    float segment_angle = (angle_end - angle_start) / 180.f * std::numbers::pi_v<float>;
    float part = segment_angle / count;
    angle_start = angle_start / 180.f * std::numbers::pi_v<float>;

    Vector2 nearPoint, farPoint;

    nearPoint = Vector3(std::cos(angle_start), std::sin(angle_start), 0.f) * radius_internal;
    farPoint = Vector3(std::cos(angle_start), std::sin(angle_start), 0.f) * radius_external;

    vb_pos->Set(0, farPoint);
    vb_pos->Set(1, nearPoint);
    vb_col->Set(0, color);
    vb_col->Set(1, color);

    for (size_t i = 1; i <= count; i++) {
        float angle = angle_start + i * part;

        nearPoint = Vector3(std::cos(angle), std::sin(angle), 0.f) * radius_internal;
        farPoint = Vector3(std::cos(angle), std::sin(angle), 0.f) * radius_external;

        vb_pos->Set(i * 2, farPoint);
        vb_pos->Set(i * 2 + 1, nearPoint);
        vb_col->Set(i*2, color);
        vb_col->Set(i*2+1, color);
    }

    frame.rotation = Vector3(0, std::numbers::pi_v<float> / 2.f, 0);
    frame.position = center;
}

void Draft::DrawSegmentY(Vector3 center, float radius_external, float angle_start, float angle_end, float radius_internal, size_t count)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.vaa->SetPrimitiveType(PrimitiveType::TriangleStrip);
    auto vb_pos = VertexBuffer<Vector2>::Create(VertexFormat::Position2D, (count + 1) * 2);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, (count + 1) * 2);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_col);

    float segment_angle = (angle_end - angle_start) / 180.f * std::numbers::pi_v<float>;
    float part = segment_angle / count;
    angle_start = angle_start / 180.f * std::numbers::pi_v<float>;

    Vector2 nearPoint, farPoint;

    nearPoint = Vector3(std::cos(angle_start), std::sin(angle_start), 0.f) * radius_internal;
    farPoint = Vector3(std::cos(angle_start), std::sin(angle_start), 0.f) * radius_external;

    vb_pos->Set(0, farPoint);
    vb_pos->Set(1, nearPoint);
    vb_col->Set(0, color);
    vb_col->Set(1, color);

    for (size_t i = 1; i <= count; i++) {
        float angle = angle_start + i * part;

        nearPoint = Vector3(std::cos(angle), std::sin(angle), 0.f) * radius_internal;
        farPoint = Vector3(std::cos(angle), std::sin(angle), 0.f) * radius_external;

        vb_pos->Set(i * 2, farPoint);
        vb_pos->Set(i * 2 + 1, nearPoint);
        vb_col->Set(i*2, color);
        vb_col->Set(i*2+1, color);
    }

    frame.rotation = Vector3(std::numbers::pi_v<float> / 2.f, 0, 0);
    frame.position = center;
}

void Draft::DrawSegmentWithFixedCountZ(Vector3 center, float radius_external, float angle_start, float angle_end, float radius_internal, size_t count)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    float segment_angle = (angle_end - angle_start) / 180.f * std::numbers::pi_v<float>;
    count = size_t(count / 2 / std::numbers::pi_v<float> * abs(segment_angle));

    count = std::max(count, 2ULL);

    frame.vaa->SetPrimitiveType(PrimitiveType::TriangleStrip);
    auto vb_pos = VertexBuffer<Vector2>::Create(VertexFormat::Position2D, (count + 1) * 2);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, (count + 1) * 2);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_col);

    float part = segment_angle / count;
    angle_start = angle_start / 180.f * std::numbers::pi_v<float>;

    Vector2 nearPoint, farPoint;

    nearPoint = Vector3(std::cos(angle_start), std::sin(angle_start), 0.f) * radius_internal;
    farPoint = Vector3(std::cos(angle_start), std::sin(angle_start), 0.f) * radius_external;

    vb_pos->Set(0, farPoint);
    vb_pos->Set(1, nearPoint);
    vb_col->Set(0, color);
    vb_col->Set(1, color);

    for (size_t i = 1; i <= count; i++) {
        float angle = angle_start + i * part;

        nearPoint = Vector3(std::cos(angle), std::sin(angle), 0.f) * radius_internal;
        farPoint = Vector3(std::cos(angle), std::sin(angle), 0.f) * radius_external;

        vb_pos->Set(i * 2, farPoint);
        vb_pos->Set(i * 2 + 1, nearPoint);
        vb_col->Set(i*2, color);
        vb_col->Set(i*2+1, color);
    }

    frame.position = center;
}

void Draft::DrawSegmentWithFixedCountX(Vector3 center, float radius_external, float angle_start, float angle_end, float radius_internal, size_t count)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    float segment_angle = (angle_end - angle_start) / 180.f * std::numbers::pi_v<float>;
    count = size_t(count / 2 / std::numbers::pi_v<float> *abs(segment_angle));

    count = std::max(count, 2ULL);

    frame.vaa->SetPrimitiveType(PrimitiveType::TriangleStrip);
    auto vb_pos = VertexBuffer<Vector3>::Create(VertexFormat::Position, (count + 1) * 2);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, (count + 1) * 2);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_col);

    float part = segment_angle / count;
    angle_start = angle_start / 180.f * std::numbers::pi_v<float>;

    Vector3 nearPoint, farPoint;

    nearPoint = Vector3(std::cos(angle_start), std::sin(angle_start), 0.f) * radius_internal;
    farPoint = Vector3(std::cos(angle_start), std::sin(angle_start), 0.f) * radius_external;

    vb_pos->Set(0, farPoint);
    vb_pos->Set(1, nearPoint);
    vb_col->Set(0, color);
    vb_col->Set(1, color);

    for (size_t i = 1; i <= count; i++) {
        float angle = angle_start + i * part;

        nearPoint = Vector3(std::cos(angle), std::sin(angle), 0.f) * radius_internal;
        farPoint = Vector3(std::cos(angle), std::sin(angle), 0.f) * radius_external;

        vb_pos->Set(i * 2, farPoint);
        vb_pos->Set(i * 2 + 1, nearPoint);
        vb_col->Set(i*2, color);
        vb_col->Set(i*2+1, color);
    }

    frame.rotation = Vector3(0, std::numbers::pi_v<float> / 2.f, 0);
    frame.position = center;
}

void Draft::DrawSegmentWithFixedCountY(Vector3 center, float radius_external, float angle_start, float angle_end, float radius_internal, size_t count)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    float segment_angle = (angle_end - angle_start) / 180.f * std::numbers::pi_v<float>;
    count = size_t(count / 2 / std::numbers::pi_v<float> *abs(segment_angle));

    count = std::max(count, 2ULL);

    frame.vaa->SetPrimitiveType(PrimitiveType::TriangleStrip);
    auto vb_pos = VertexBuffer<Vector3>::Create(VertexFormat::Position, (count + 1) * 2);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, (count + 1) * 2);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_col);

    float part = segment_angle / count;
    angle_start = angle_start / 180.f * std::numbers::pi_v<float>;

    Vector3 nearPoint, farPoint;

    nearPoint = Vector3(std::cos(angle_start), std::sin(angle_start), 0.f) * radius_internal;
    farPoint = Vector3(std::cos(angle_start), std::sin(angle_start), 0.f) * radius_external;

    vb_pos->Set(0, farPoint);
    vb_pos->Set(1, nearPoint);
    vb_col->Set(0, color);
    vb_col->Set(1, color);

    for (size_t i = 1; i <= count; i++) {
        float angle = angle_start + i * part;

        nearPoint = Vector3(std::cos(angle), std::sin(angle), 0.f) * radius_internal;
        farPoint = Vector3(std::cos(angle), std::sin(angle), 0.f) * radius_external;

        vb_pos->Set(i * 2, farPoint);
        vb_pos->Set(i * 2 + 1, nearPoint);
        vb_col->Set(i*2, color);
        vb_col->Set(i*2+1, color);
    }

    frame.rotation = Vector3(std::numbers::pi_v<float> / 2.f, 0, 0);
    frame.position = center;
}


void Draft::DrawLine(Vector2 start, Vector2 end) {
    Frame& frame = frameMap[PrimitiveType::Lines];
    auto vb_pos = std::dynamic_pointer_cast<VertexBuffer<Vector3>>(frame.vaa->Get(VertexFormat::Position));
    auto vb_col = std::dynamic_pointer_cast<VertexBuffer<RGBA>>(frame.vaa->Get(VertexFormat::Color));
    uint32_t si = (uint32_t)vb_pos->Size();

    vb_pos->Append({ start.x, start.y, 0 });
    vb_pos->Append({ end.x, end.y, 0 });
    vb_col->Append(color);
    vb_col->Append(color);
    frame.vaa->AddIndices({ si, si + 1 });
}

void Draft::DrawLine(Vector2 start, float length, float rot, float thickness)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.vaa->SetPrimitiveType(PrimitiveType::TriangleStrip);
    auto vb_pos = VertexBuffer<Vector2>::Create(VertexFormat::Position2D, 4);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, 4);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_col);

    for (int i = 0; i < 4; i++) {
        vb_col->Set(i, color);
    }

    float t = thickness / 2.f;

    vb_pos->Set(0, { 0.f, -t});
    vb_pos->Set(1, { 0.f, t});
    vb_pos->Set(2, { length, -t});
    vb_pos->Set(3, { length, t});

    constexpr float M_PI = 3.14159265f;

    // В градусы
    auto roll = rot / 180.0f * M_PI;

    frame.position = start;
    frame.rotation = { 0, 0, roll }; // XYZ: Pitch, Yaw, Roll
}

void Draft::DrawRay(Vector2 start, Vector2 direction, float length) {
    Vector2 end = { start.x + direction.x * length, start.y + direction.y * length };
    DrawLine(start, end);
}

void Draft::DrawParticles(std::vector<Vector2> const& points)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.vaa->SetPrimitiveType(PrimitiveType::Points);
    auto vb_pos = VertexBuffer<Vector2>::Create(VertexFormat::Position2D, points.size());
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, points.size());
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_col);

    for (size_t i = 0; i < points.size(); i++)
    {
        vb_pos->Set(i, points[i]);
        vb_col->Set(i, color);
    }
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

    frame.vaa->SetPrimitiveType(PrimitiveType::LineStrip);
    auto vb_pos = VertexBuffer<Vector2>::Create(VertexFormat::Position2D, count + 1);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, count + 1);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_col);

    frame.position = center;

    float part = 2 * std::numbers::pi_v<float> / count;

    for (size_t i = 0; i < count; i++) {
        float angle = i * part;
        float x = r_x * std::cos(angle);
        float y = r_y * std::sin(angle);
        vb_pos->Set(i, { x, y });
        vb_col->Set(i, color);
    }

    vb_pos->Set(count, vb_pos->At(0));
    vb_col->Set(count, vb_col->At(0));
}

void Draft::DrawCapsuleFrame(Vector2 center, Vector2 size)
{
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.vaa->SetPrimitiveType(PrimitiveType::LineStrip);
    auto vb_pos = VertexBuffer<Vector2>::Create(VertexFormat::Position2D, 35);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, 35);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_col);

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
        vb_pos->Set(j, { x, y });
        vb_col->Set(j, color);
        j++;
    }

    for (size_t i = 16; i < 33; i++) {
        float angle = start + i * part;

        x = -delta.x + r * std::cos(angle);
        y = -delta.y + r * std::sin(angle);
        vb_pos->Set(j, { x, y });
        vb_col->Set(j, color);
        j++;
    }

    vb_pos->Set(34, vb_pos->At(0));
    vb_col->Set(34, vb_col->At(0));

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

    frame.vaa->SetPrimitiveType(PrimitiveType::TriangleFan);
    auto vb_pos = VertexBuffer<Vector2>::Create(VertexFormat::Position2D, 4);
    auto vb_uv = VertexBuffer<Vector2>::Create(VertexFormat::UV, 4);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, 4);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_uv);
    frame.vaa->Add(vb_col);

    frame.texture = texture;

    float k = 1.f;

    //auto cam = EditorCamera::GetActiveCamera();
    //if (cam) {
    //    k = cam->GetView().GetScale();
    //}

    auto p = position;
    auto s = Vector2(texture->GetSize()) * (1.5f / k);
    p -= s / 2;

    vb_pos->Set(0, { p.x, p.y });
    vb_pos->Set(1, { p.x + s.x, p.y });
    vb_pos->Set(2, { p.x + s.x, p.y + s.y });
    vb_pos->Set(3, { p.x, p.y + s.y });

    vb_uv->Set(0, { 0, 0 });
    vb_uv->Set(1, { 1, 0 });
    vb_uv->Set(2, { 1, 1 });
    vb_uv->Set(3, { 0, 1 });

    vb_col->Resize(4, RGBA::White);
}

void Draft::DrawIcon(IconType type, Vector3 position)
{
    auto texture = GetIconByType(type);

    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.vaa->SetPrimitiveType(PrimitiveType::TriangleFan);
    auto vb_pos = VertexBuffer<Vector3>::Create(VertexFormat::Position, 4);
    auto vb_uv = VertexBuffer<Vector2>::Create(VertexFormat::UV, 4);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, 4);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_uv);
    frame.vaa->Add(vb_col);

    frame.texture = texture;

    float k = 1.f;

    //auto cam = EditorCamera::GetActiveCamera();
    //if (cam) {
    //    k = cam->GetView().GetScale();
    //}

    frame.position = position;
    auto s = Vector2(texture->GetSize()) * (1.5f / k) / 2.f;
    //p -= Vector3(s / 2);

    vb_pos->Set(0, { -s.x, -s.y, 0 });
    vb_pos->Set(1, {  s.x, -s.y, 0 });
    vb_pos->Set(2, {  s.x,  s.y, 0 });
    vb_pos->Set(3, { -s.x,  s.y, 0 });

    vb_uv->Set(0, { 0, 0 });
    vb_uv->Set(1, { 1, 0 });
    vb_uv->Set(2, { 1, 1 });
    vb_uv->Set(3, { 0, 1 });

    vb_col->Resize(4, RGBA::White);

    frame.lookAtCamera = true;
}

void Draft::DrawTexture(std::shared_ptr<GPUTexture> texture, Vector2 position, Vector2 size) {
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.vaa->SetPrimitiveType(PrimitiveType::TriangleFan);
    auto vb_pos = VertexBuffer<Vector2>::Create(VertexFormat::Position2D, 4);
    auto vb_uv = VertexBuffer<Vector2>::Create(VertexFormat::UV, 4);
    auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, 4);
    frame.vaa->Add(vb_pos);
    frame.vaa->Add(vb_uv);
    frame.vaa->Add(vb_col);

    frame.texture = texture;

    vb_pos->Set(0, { position.x, position.y });
    vb_pos->Set(1, { position.x + size.x, position.y });
    vb_pos->Set(2, { position.x + size.x, position.y + size.y });
    vb_pos->Set(3, { position.x, position.y + size.y });

    vb_uv->Set(0, { 0, 0 });
    vb_uv->Set(1, { 1, 0 });
    vb_uv->Set(2, { 1, 1 });
    vb_uv->Set(3, { 0, 1 });

    vb_col->Resize(4, RGBA::White);
}