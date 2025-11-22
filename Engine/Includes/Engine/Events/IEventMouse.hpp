#pragma once
#include <array>
#include <Engine/Events/Events.hpp>
#include <Engine/Core/Vector2.hpp>

struct ENGINE_API MouseData {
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

	Vector2 screenPosition;		// система координат экрана
	Vector2 windowPosition{ Vector2::invalid };	// система координат окна
	Vector2 mappedPosition{ Vector2::invalid };	// система координат мира
	Vector2 delta{ 0,0 };						// смещение относительно предыдущего положения

	std::array<ButtonState, (size_t)MouseButton::Count> 
			keys;				// 5 клавиш мыши

	std::array<float, (size_t)MouseButton::Count> times;

	Vector2 wheel;				// смещение прокрутки
};

struct ENGINE_API IMouseWheelObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseWheelObject(MouseData) = 0;
};

struct ENGINE_API IMousePressObjectHandler : virtual IBaseEventHandler {
	virtual void OnMousePressObject(MouseData) = 0;
};

//struct IMousePressOutObjectHandler : virtual IBaseEventHandler {
//	virtual void OnMousePressOutObject(MouseData) = 0;
//};

struct ENGINE_API IMouseReleaseObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseReleaseObject(MouseData) = 0;
};

struct ENGINE_API IMouseEnterObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseEnterObject(MouseData) = 0;
};

struct ENGINE_API IMouseLeaveObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseLeaveObject(MouseData) = 0;
};