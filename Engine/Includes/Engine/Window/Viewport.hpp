#pragma once
#include <Engine/Settings.hpp>

struct ENGINE_API Viewport
{
	Viewport() = default;
	Viewport(float left, float top, float width, float height);
	// 0..1
	void SetLeft(float v);
	// 0..1
	void SetTop(float v);
	// 0..1
	void SetWidth(float v);
	// 0..1
	void SetHeight(float v);

	const float& GetLeft() const;
	const float& GetTop() const;
	const float& GetWidth() const;
	const float& GetHeight() const;

private:
	float
		top{ 0.0f },
		left{ 0.0f },
		width{ 1.0f },
		height{ 1.0f };
};