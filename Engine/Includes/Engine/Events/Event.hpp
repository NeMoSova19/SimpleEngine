#pragma once
#include <Engine/Input/Mouse.hpp>
#include <Engine/Input/Keyboard.hpp>

struct ENGINE_API Event {

    enum class Type : uint8_t{
        None,

        WindowCreate,
        WindowResize,
        WindowActivate,
        WindowSetFocus,
        WindowLostFocus,

        MouseMove,
        MouseLeave,
        MouseEnter,
        MousePress,
        MouseRelease,
        MouseWheel,

        KeyboardPress,
        KeyboardRelease,
        KeyboardChar
    } type;

    static std::string Type2String(Type const& t);

    Event() = default;
    Event(Type type) : type(type) {}
    Event(Type type, bool any) : type(type) { PushToQueue(); }


    struct SizeEvent
    {
        int width;  //!< New width, in pixels
        int height; //!< New height, in pixels
    };

    struct WindowActivateEvent
    {
        int ActivationState;  //!< содержит состояние активации (WA_INACTIVE, WA_ACTIVE, WA_CLICKACTIVE)
        int Minimized;        //!< может содержать информацию о минимизации (обычно не используется)
    };

    struct KeyEvent
    {
        Keyboard::Key   code;          //!< Code of the key that has been pressed
    };

    struct CharEvent
    {
        wchar_t character;     //!< character in win1251 codepage
    };

    struct MouseMoveEvent
    {
        int x; //!< X position of the mouse pointer, relative to the left of the owner window
        int y; //!< Y position of the mouse pointer, relative to the top of the owner window
    };

    struct MouseButtonEvent
    {
        Mouse::Button button; //!< Code of the button that has been pressed
        int           x;      //!< X position of the mouse pointer, relative to the left of the owner window
        int           y;      //!< Y position of the mouse pointer, relative to the top of the owner window
    };

    struct MouseWheelEvent
    {
        Vector2i    delta; //!< Wheel offset (positive is up/left, negative is down/right). High-precision mice may use non-integral offsets.
        int         x;     //!< X position of the mouse pointer, relative to the left of the owner window
        int         y;     //!< Y position of the mouse pointer, relative to the top of the owner window
    };

    union
    {
        SizeEvent             size;              //!< Size event parameters (Event::Resized)
        WindowActivateEvent   windowActivate;
        MouseMoveEvent        mouseMove;         //!< Mouse move event parameters (Event::MouseMoved)
        MouseButtonEvent      mouseButton;       //!< Mouse button event parameters (Event::MouseButtonPressed, Event::MouseButtonReleased)
        MouseWheelEvent       mouseWheel;  //!< Mouse wheel event parameters (Event::MouseWheelScrolled)
        KeyEvent              key;
        CharEvent             character;
    };

    void PushToQueue();
    static bool PullEvents(Event& e);
    static void PushToQueue(Event&& e);
};