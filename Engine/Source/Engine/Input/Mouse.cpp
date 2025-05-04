#include <Engine/Input/Mouse.hpp>
#include <Windows.h>

bool Mouse::IsButtonPressed(Button button) {
    return keys[(size_t)button];
}

bool Mouse::IsButtonReleased(Button button) {
    return !keys[(size_t)button];
}

Vector2i Mouse::GetWheel()
{
    return wheel;
}

void Mouse::ResetWheel()
{
    wheel.x = 0;
    wheel.y = 0;
}
