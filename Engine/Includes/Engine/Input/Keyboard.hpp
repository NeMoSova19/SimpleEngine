#pragma once
#include <bitset>
#include <Engine/Settings.hpp>

struct ENGINE_API Keyboard
{
    enum class Key
    {
        None = -1,        //!< Unhandled key


        Backspace = 8,    //!< Backspace
        Tab = 9,          //!< Tab
        Enter = 13,       //!< Enter
        Shift = 16,       //
        Control = 17,     ////////////////////////////////////
        Alt = 18,         //
        Escape = 27,      //!< The Escape key
        Space = 32,       //!< Spacebar
        PageUp = 33,      //!< Page Up
        PageDown = 34,    //!< Page Down
        End = 35,         //!< End
        Home = 36,        //!< Home
        Left = 37,        //!< Left Arrow
        Up = 38,          //!< Up Arrow
        Right = 39,       //!< Right Arrow
        Down = 40,        //!< Down Arrow
        Insert = 45,      //!< Insert
        Delete = 46,      //!< Delete

        Num0 = 48,       //!< The 0 key
        Num1 = 49,       //!< The 1 key
        Num2 = 50,       //!< The 2 key
        Num3 = 51,       //!< The 3 key
        Num4 = 52,       //!< The 4 key
        Num5 = 53,       //!< The 5 key
        Num6 = 54,       //!< The 6 key
        Num7 = 55,       //!< The 7 key
        Num8 = 56,       //!< The 8 key
        Num9 = 57,       //!< The 9 key

        A = 65,          //!< The A key
        B = 66,          //!< The B key
        C = 67,          //!< The C key
        D = 68,          //!< The D key
        E = 69,          //!< The E key
        F = 70,          //!< The F key
        G = 71,          //!< The G key
        H = 72,          //!< The H key
        I = 73,          //!< The I key
        J = 74,          //!< The J key
        K = 75,          //!< The K key
        L = 76,          //!< The L key
        M = 77,          //!< The M key
        N = 78,          //!< The N key
        O = 79,          //!< The O key
        P = 80,          //!< The P key
        Q = 81,          //!< The Q key
        R = 82,          //!< The R key
        S = 83,          //!< The S key
        T = 84,          //!< The T key
        U = 85,          //!< The U key
        V = 86,          //!< The V key
        W = 87,          //!< The W key
        X = 88,          //!< The X key
        Y = 89,          //!< The Y key
        Z = 90,          //!< The Z key

        LSystem = 91,     //!< Left Windows key
        RSystem = 92,     //!< Right Windows key
        Menu = 93,        //!< Application key

        Numpad0 = 96,     //!< Numpad 0
        Numpad1 = 97,     //!< Numpad 1
        Numpad2 = 98,     //!< Numpad 2
        Numpad3 = 99,     //!< Numpad 3
        Numpad4 = 100,    //!< Numpad 4
        Numpad5 = 101,    //!< Numpad 5
        Numpad6 = 102,    //!< Numpad 6
        Numpad7 = 103,    //!< Numpad 7
        Numpad8 = 104,    //!< Numpad 8
        Numpad9 = 105,    //!< Numpad 9
        Multiply = 106,   //!< Numpad *
        Add = 107,        //!< Numpad +
        Subtract = 109,   //!< Numpad -
        Divide = 111,     //!< Numpad /

        F1 = 112,         //!< F1
        F2 = 113,         //!< F2
        F3 = 114,         //!< F3
        F4 = 115,         //!< F4
        F5 = 116,         //!< F5
        F6 = 117,         //!< F6
        F7 = 118,         //!< F7
        F8 = 119,         //!< F8
        F9 = 120,         //!< F9
        F10 = 121,        //!< F10
        F11 = 122,        //!< F11
        F12 = 123,        //!< F12
        F13 = 124,        //!< F13
        F14 = 125,        //!< F14
        F15 = 126,        //!< F15
        F16 = 127,        //!< F16
        F17 = 128,        //!< F17
        F18 = 129,        //!< F18
        F19 = 130,        //!< F19
        F20 = 131,        //!< F20
        F21 = 132,        //!< F21
        F22 = 133,        //!< F22
        F23 = 134,        //!< F23
        F24 = 135,        //!< F24

        LShift = 160,     //!< Left Shift
        RShift = 161,     //!< Right Shift
        LControl = 162,   //!< Left Control
        RControl = 163,   //!< Right Control
        LAlt = 164,       //!< Left Alt
        RAlt = 165,       //!< Right Alt
        Semicolon = 186,  //!< ; key
        Equal = 187,      //!< = key
        Comma = 188,      //!< , key
        Hyphen = 189,     //!< - key (hyphen)
        Period = 190,     //!< . key
        Slash = 191,      //!< / key
        Grave = 192,      //!< ` key
        LBracket = 219,   //!< [ key
        Backslash = 220,  //!< \ key
        RBracket = 221,   //!< ] key
        Apostrophe = 222, //!< ' key

        __Count = 256     //!< Total count
    };

    static bool IsKeyPressed(Key button);

    static bool IsKeyReleased(Key button);

    static inline std::bitset<(size_t)Key::__Count> keys; // текущее состояние каждой клавиши
};