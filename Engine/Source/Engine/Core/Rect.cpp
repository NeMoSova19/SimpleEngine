#include <Engine/Core/Rect.hpp>

		Rect::Rect(float left, float top, float right, float bottom) : left(left), top(top), right(right), bottom(bottom) {}

		Rect::Rect(Vector2 left_top, Vector2 right_bottom) : left(left_top.x), top(left_top.y), right(right_bottom.x), bottom(right_bottom.y) {}

Vector2 Rect::LeftTop() const { return { left, top }; }

Vector2 Rect::RightBottom() const { return { right, bottom }; }

Vector2 Rect::Plus() const { return { right + left, bottom + top }; }

Vector2 Rect::Minus() const { return { right - left, bottom - top }; }

bool	Rect::IsZero() const { return !(left || top || right || bottom); }

bool	Rect::Contains(Vector2 const& point) const { return left <= point.x && point.x <= right && top <= point.y && point.y <= bottom; }