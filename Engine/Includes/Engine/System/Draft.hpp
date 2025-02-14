#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <queue>

struct Camera;

struct Draft {
    Draft(Camera* camera) : camera(camera) {}
    struct Frame {
        sf::VertexArray va;
        sf::Texture* texture{ nullptr };
    };
    Camera* camera{ nullptr };

    const std::deque<Frame> Iterate() const;
    void SetColor(sf::Color color);

    // DRAWS
    // NOT FILL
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
    void DrawRect(Vector2 center, Vector2 size);
    void DrawRect(float left, float top, float right, float bottom);

    void DrawCircle(Vector2 center, float radius, size_t count = 32);
    void DrawEllipse(Vector2 center, float r_x, float r_y, size_t count = 32);
    void DrawCapsule(Vector2 center, Vector2 size);
    
    
    // TEXTURE
    void DrawTexture(sf::Texture* texture, Vector2 position, Vector2 size);

private:
    sf::Color color{ sf::Color::White };
    std::queue<Frame> frameQueue;
};
