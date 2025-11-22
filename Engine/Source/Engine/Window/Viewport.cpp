#include <Engine/Window/Viewport.hpp>
#include <algorithm>

Viewport::Viewport(float left, float top, float width, float height) :
	left(left), top(top), width(width), height(height)
{
}

void Viewport::SetLeft(float v)
{
	left = std::clamp(v, -1.f, 1.f);
}

void Viewport::SetTop(float v)
{
	top = std::clamp(v, -1.f, 1.f);
}

void Viewport::SetWidth(float v)
{
	width = std::clamp(v, -1.f, 1.f);
}

void Viewport::SetHeight(float v)
{
	height = std::clamp(v, -1.f, 1.f);
}

const float& Viewport::GetLeft() const
{
	return left;
}

const float& Viewport::GetTop() const
{
	return top;
}

const float& Viewport::GetWidth() const
{
	return width;
}

const float& Viewport::GetHeight() const
{
	return height;
}


