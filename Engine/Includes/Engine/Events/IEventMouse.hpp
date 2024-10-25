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
	virtual void OnMouseMove(MouseData) = 0;
};

struct IMouseWheelHandler : virtual IBaseEventHandler {
	virtual void OnMouseWheel(MouseData) = 0;
};

struct IMousePressHandler : virtual IBaseEventHandler {
	virtual void OnMousePress(MouseData) = 0;
};

struct IMouseReleaseHandler : virtual IBaseEventHandler {
	virtual void OnMouseRelease(MouseData) = 0;
};

struct IMouseGrabObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseGrabObject(MouseData) = 0;
};

struct IMouseWheelObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseWheelObject(MouseData) = 0;
};

struct IMousePressObjectHandler : virtual IBaseEventHandler {
	virtual void OnMousePressObject(MouseData) = 0;
};

struct IMousePressOutObjectHandler : virtual IBaseEventHandler {
	virtual void OnMousePressOutObject(MouseData) = 0;
};

struct IMouseReleaseObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseReleaseObject(MouseData) = 0;
};

struct IMouseEnterObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseEnterObject(MouseData) = 0;
};

struct IMouseLeaveObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseLeaveObject(MouseData) = 0;
};

struct IMouseEnterWindowHandler : virtual IBaseEventHandler {
	virtual void OnMouseEnterWindow() = 0;
};

struct IMouseLeaveWindowHandler : virtual IBaseEventHandler {
	virtual void OnMouseLeaveWindow() = 0;
};

struct IMouseHoldHandler : virtual IBaseEventHandler {
	virtual void CallMouseHoldStart() {}
	virtual void CallMouseHoldUpdate() {}
	virtual void CallMouseHoldStop() {}
};

struct IMouseGrabHandler : virtual IBaseEventHandler {
	virtual void CallMouseGrabStart() {}
	virtual void CallMouseGrabUpdate() {}
	virtual void CallMouseGrabStop() {}
};
