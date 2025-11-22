#pragma once
#include <bitset>
#include <Engine/Core/Vector2.hpp>

struct ENGINE_API Mouse
{
    // названия клавиш мыши
    enum class Button : uint8_t
    {
        Left,
        Right,
        Middle,
        Side1,
        Side2,
        Count
    };

    enum Wheel
    {
        VerticalWheel,  //!< The vertical mouse wheel
        HorizontalWheel //!< The horizontal mouse wheel
    };

    static bool IsButtonPressed(Button button);

    static bool IsButtonReleased(Button button);

    static Vector2i GetWheel();

    static void ResetWheel();

    
    static inline Vector2i pos;
    static inline Vector2i wheel;
    static inline std::bitset<(size_t)Button::Count> keys; // текущее состояние каждой клавиши
};