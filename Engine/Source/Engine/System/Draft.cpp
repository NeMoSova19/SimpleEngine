#include <Engine/System/Draft.hpp>
#include <cmath>

const std::deque<Draft::Frame> Draft::Iterate() const {
    return frameQueue._Get_container();
}

void Draft::SetColor(sf::Color color) {
    this->color = color;
}

void Draft::DrawRect(Vector2 center, Vector2 size) {
    DrawRect(center.x - size.x / 2, center.y - size.y / 2, center.x + size.x / 2, center.y + size.y / 2);
}

void Draft::DrawRect(float left, float top, float right, float bottom) {
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va.setPrimitiveType(sf::TriangleFan);
    frame.va.resize(4);
    for (int i = 0; i < 4; i++) {
        frame.va[i].color = color;
    }

    frame.va[0].position = { left, top };
    frame.va[1].position = { right, top };
    frame.va[2].position = { right, bottom };
    frame.va[3].position = { left, bottom };
}

void Draft::DrawRectFrame(Vector2 center, Vector2 size) {
    DrawRectFrame(center.x - size.x / 2, center.y - size.y / 2, center.x + size.x / 2, center.y + size.y / 2);
}

void Draft::DrawRectFrame(float left, float top, float right, float bottom) {
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va.setPrimitiveType(sf::LineStrip);
    frame.va.resize(5);
    for (int i = 0; i < 5; i++) {
        frame.va[i].color = color;
    }

    frame.va[0].position = { left, top };
    frame.va[1].position = { right, top };
    frame.va[2].position = { right, bottom };
    frame.va[3].position = { left, bottom };
    frame.va[4].position = { left, top };
}

void Draft::DrawCircle(Vector2 center, float radius, size_t count) {
    DrawEllipse(center, radius, radius, count);
}

void Draft::DrawEllipse(Vector2 center, float r_x, float r_y, size_t count) {
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va.setPrimitiveType(sf::LineStrip);
    frame.va.resize(count + 1);

    for (size_t i = 0; i < count; i++) {
        float angle = i * 2 * 3.14159268f / count;
        float x = center.x + r_x * std::cos(angle);
        float y = center.y + r_y * std::sin(angle);
        frame.va[i].position = { x, y };
        frame.va[i].color = color;
    }

    frame.va[count] = frame.va[0];
}

void Draft::DrawLine(Vector2 start, Vector2 end) {
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.va.setPrimitiveType(sf::Lines);
    frame.va.resize(2);

    frame.va[0].position = { start.x, start.y };
    frame.va[0].color = color;
    frame.va[1].position = { end.x, end.y };
    frame.va[1].color = color;
}

void Draft::DrawRay(Vector2 start, Vector2 direction, float length) {
    Vector2 end = { start.x + direction.x * length, start.y + direction.y * length };
    DrawLine(start, end);
}

void Draft::DrawTexture(sf::Texture* texture, Vector2 position, Vector2 size) {
    frameQueue.push(Frame());
    Frame& frame = frameQueue.back();

    frame.texture = texture;
    frame.va.setPrimitiveType(sf::Quads);
    frame.va.resize(4);

    frame.va[0].position = { position.x, position.y };
    frame.va[1].position = { position.x + size.x, position.y };
    frame.va[2].position = { position.x + size.x, position.y + size.y };
    frame.va[3].position = { position.x, position.y + size.y };

    frame.va[0].texCoords = { 0, 0 };
    frame.va[1].texCoords = { static_cast<float>(texture->getSize().x), 0 };
    frame.va[2].texCoords = { static_cast<float>(texture->getSize().x), static_cast<float>(texture->getSize().y) };
    frame.va[3].texCoords = { 0, static_cast<float>(texture->getSize().y) };
}
