#include <Engine/Input/Keyboard.hpp>

bool Keyboard::IsKeyPressed(Key button)
{
    return keys[(size_t)button];
}

bool Keyboard::IsKeyReleased(Key button)
{
    return !keys[(size_t)button];
}
