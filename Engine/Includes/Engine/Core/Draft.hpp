#pragma once
#include <Engine/Core/Vector2.hpp>
#include <Engine/Core/Vector3.hpp>
#include <Engine/Graphics/Texture.hpp>
#include <queue>

struct Camera;
struct Vertex2DArray;
struct Vertex3DArray;

struct Draft {
    Draft() {}
    Draft(Camera* camera) {}
    struct alignas(16) Frame {
        std::shared_ptr<Vertex2DArray> va;
        std::shared_ptr<Vertex3DArray> va3d;
        std::shared_ptr<GPUTexture> texture;
        Vector3 position;
        Vector3 scale{ 1.f };
        Vector3 rotation;
        bool lookAtCamera{ false };
    };

    enum class IconType {
        Text,
        Camera,
        AudioEmitter,
        AudioListener,
        Light,
        Other
    };

    const std::deque<Frame> Iterate() const;
    void SetColor(RGBA color);

    // DRAWS
    // NOT FILL
    void DrawCubeFrame(Vector3 center, Vector3 size);
    void DrawLine(Vector3 start, Vector3 end, float thickness = 1.f);
    void DrawLine(Vector3 start, float length, Vector3 rot, float thickness = 1.f);

    void DrawRectFrame(Vector2 center, Vector2 size);
    void DrawRectFrameEx(Vector2 center, Vector2 size);
    void DrawRectFrame(float left, float top, float right, float bottom);
    void DrawRectFrameEx(float left, float top, float right, float bottom);

    void DrawCircleFrame(Vector2 center, float radius, size_t count = 32);
    void DrawEllipseFrame(Vector2 center, float r_x, float r_y, size_t count = 32);
    void DrawCapsuleFrame(Vector2 center, Vector2 size);
    
    void DrawLine(Vector2 start, Vector2 end);
    void DrawRay(Vector2 start, Vector2 direction, float length);
    
    void DrawParticles(std::vector<Vector2> const& points);
    Frame& GetRawFrame();
    
    // FILL
    void DrawCube(Vector3 center, Vector3 size);
    void DrawPlane(Vector3 center, Vector2 size, Vector3 normal);

    void DrawRect(Vector2 center, Vector2 size);
    void DrawRect(float left, float top, float right, float bottom);

    void DrawCircle(Vector2 center, float radius, size_t count = 32);
    void DrawEllipse(Vector2 center, float r_x, float r_y, size_t count = 32);
    void DrawCapsule(Vector2 center, Vector2 size);
    
    
    // TEXTURE
    void DrawIcon(IconType type, Vector2 position);
    void DrawIcon(IconType type, Vector3 position);
    void DrawTexture(std::shared_ptr<GPUTexture> texture, Vector2 position, Vector2 size);

private:
    RGBA color;
    std::queue<Frame> frameQueue;
};
