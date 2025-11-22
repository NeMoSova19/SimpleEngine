#pragma once
#include <Engine/Core/Vector2.hpp>
#include <Engine/Core/Vector3.hpp>
#include <Engine/Graphics/Texture.hpp>
#include <Engine/Graphics/Vertex3D.hpp>
#include <queue>

struct ENGINE_API Draft {
    Draft() {}
    struct alignas(16) Frame {
        std::shared_ptr<VertexAdvanced> vaa{ VertexAdvanced::Create() };
        //std::shared_ptr<Vertex3DArray> va3d;
        std::shared_ptr<GPUTexture> texture;
        Vector3 position;
        Vector3 scale{ 1.f };
        Vector3 rotation;
        bool lookAtCamera{ false };
    };

    static inline std::map<PrimitiveType, Frame> frameMap;

    static void InitFrameMap();

    enum class IconType {
        Text,
        Camera,
        AudioEmitter,
        AudioListener,
        Light,
        Other
    };

    const std::deque<Frame> Iterate() const;
    static void SetColor(RGBA color);

    // DRAWS
    // NOT FILL
    static void DrawCubeFrame(Vector3 center, Vector3 size);
    static void DrawLine(Vector3 start, Vector3 end, float thickness = 1.f);
    void DrawLine(Vector3 start, float length, Vector3 rot, float thickness = 1.f);

    void DrawRectFrame(Vector2 center, Vector2 size);
    void DrawRectFrameEx(Vector2 center, Vector2 size);
    void DrawRectFrame(float left, float top, float right, float bottom);
    void DrawRectFrameEx(float left, float top, float right, float bottom);

    void DrawCircleFrame(Vector2 center, float radius, size_t count = 32);
    void DrawEllipseFrame(Vector2 center, float r_x, float r_y, size_t count = 32);
    void DrawCapsuleFrame(Vector2 center, Vector2 size);
    
    static void DrawLine(Vector2 start, Vector2 end);
    void DrawRay(Vector2 start, Vector2 direction, float length);
    
    void DrawParticles(std::vector<Vector2> const& points);
    Frame& GetRawFrame();
    
    // FILL
    void DrawCube(Vector3 center, Vector3 size);
    void DrawPlane(Vector3 center, Vector2 size, Vector3 normal);

    static void DrawRect(Vector3 center, Vector2 size);
    static void DrawRect(Vector2 center, Vector2 size);
    static void DrawRect(float left, float top, float right, float bottom, float z = 0);

    void DrawCircle(Vector2 center, float radius, size_t count = 32);
    void DrawEllipse(Vector2 center, float r_x, float r_y, size_t count = 32);
    void DrawCapsule(Vector2 center, Vector2 size);

    void DrawSegmentZ(Vector3 center, float radius_external, float angle_start, float angle_end, float radius_internal = 0, size_t count = 32);
    void DrawSegmentX(Vector3 center, float radius_external, float angle_start, float angle_end, float radius_internal = 0, size_t count = 32);
    void DrawSegmentY(Vector3 center, float radius_external, float angle_start, float angle_end, float radius_internal = 0, size_t count = 32);
    void DrawSegmentWithFixedCountZ(Vector3 center, float radius_external, float angle_start, float angle_end, float radius_internal = 0, size_t count = 32);
    void DrawSegmentWithFixedCountX(Vector3 center, float radius_external, float angle_start, float angle_end, float radius_internal = 0, size_t count = 32);
    void DrawSegmentWithFixedCountY(Vector3 center, float radius_external, float angle_start, float angle_end, float radius_internal = 0, size_t count = 32);
    
    void DrawLine(Vector2 start, float length, float rot, float thickness = 1.f);
    
    // TEXTURE
    void DrawIcon(IconType type, Vector2 position);
    void DrawIcon(IconType type, Vector3 position);
    void DrawTexture(std::shared_ptr<GPUTexture> texture, Vector2 position, Vector2 size);

private:
    static RGBA color;
    std::queue<Frame> frameQueue;
};
