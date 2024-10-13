#pragma once
#include <array>
#include <Engine/Events/Events.hpp>
#include <Engine/System/StandartTypes.hpp>

struct MouseData {
	enum class MouseButton : uint8_t // названия клавиш мыши
	{
		Left,
		Right,
		Middle,
		Side1,
		Side2,
		Count
	};
	
	enum class ButtonState : uint8_t // состояние клавиш мыши
	{
		NotPress,
		Press,
		Hold,
		Grab,
		Release
	};

	//Vector2 screenPosition;		// система координат экрана
	Vector2 windowPosition{ Vector2::invalid };	// система координат окна
	Vector2 mappedPosition{ Vector2::invalid };	// система координат мира
	Vector2 delta{ 0,0 };						// смещение относительно предыдущего положения
	Vector2 deltaFromGrabStart{ 0,0 };			// смещение относительно места захвата

	std::array<ButtonState, (size_t)MouseButton::Count> 
			keys;				// 5 клавиш мыши

	Vector2 wheel;				// смещение прокрутки
};

struct IMouseMoveHandler : virtual IBaseEventHandler {
	virtual void OnMouseMove(MouseData) {};
};

struct IMouseWheelHandler : virtual IBaseEventHandler {
	virtual void OnMouseWheel(MouseData) {};
};

struct IMousePressHandler : virtual IBaseEventHandler {
	virtual void OnMousePress(MouseData) {};
};

struct IMouseReleaseHandler : virtual IBaseEventHandler {
	virtual void OnMouseRelease(MouseData) {};
};

struct IMouseGrabObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseGrabObject(MouseData) {};
};

struct IMouseWheelObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseWheelObject(MouseData) {};
};

struct IMousePressObjectHandler : virtual IBaseEventHandler {
	virtual void OnMousePressObject(MouseData) {};
};

struct IMousePressOutObjectHandler : virtual IBaseEventHandler {
	virtual void OnMousePressOutObject(MouseData) {};
};

struct IMouseReleaseObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseReleaseObject(MouseData) {};
};

struct IMouseEnterObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseEnterObject(MouseData) {};
};

struct IMouseLeaveObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseLeaveObject(MouseData) {};
};

struct IMouseEnterWindowHandler : virtual IBaseEventHandler {
	virtual void OnMouseEnterWindow() {};
};

struct IMouseLeaveWindowHandler : virtual IBaseEventHandler {
	virtual void OnMouseLeaveWindow() {};
};