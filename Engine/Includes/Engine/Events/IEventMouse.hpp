#pragma once
#include <Engine/Events/Events.hpp>
#include <Engine/System/StandartTypes.hpp>
#include <Engine/System/SuperMouse.hpp>

struct GrabData : IBaseEventData {
	Vector2 start_pos;
	Vector2 now_pos;
	Vector2 delta_frame;
};

struct Vec2Data : IBaseEventData {
	Vector2 pos;
};

struct MouseButtonData : IBaseEventData {
	MouseButton but;
};

struct WheelOrderData : IBaseEventData {
	Vector2 delta;
	size_t order;
};

struct IEventMouse : virtual IBaseEventHandler {

	virtual void OnMouseMove() {};
	virtual void OnMouseWheel(Vector2) {};
	virtual void OnMousePress(MouseButton) {};
	virtual void OnMouseRelease(MouseButton) {};
	virtual void OnMouseGrabObject(GrabData) {};
	virtual void OnMouseWheelObject(Vector2, size_t order) {};
	virtual void OnMousePressObject(MouseButton) {};
	virtual void OnMousePressOutObject(MouseButton) {};
	virtual void OnMouseReleaseObject(MouseButton) {};
	virtual void OnMouseEnterObject() {};
	virtual void OnMouseLeaveObject() {};
	virtual void OnMouseEnterWindow() {};
	virtual void OnMouseLeaveWindow() {};
};


struct IMouseMoveHandler : virtual IBaseEventHandler {
	virtual void OnMouseMove(std::shared_ptr<IBaseEventData>) {};
};

struct IMouseWheelHandler : virtual IBaseEventHandler {
	virtual void OnMouseWheel(std::shared_ptr<Vec2Data>) {};
};

struct IMousePressHandler : virtual IBaseEventHandler {
	virtual void OnMousePress(std::shared_ptr<Vec2Data>) {};
};

struct IMouseReleaseHandler : virtual IBaseEventHandler {
	virtual void OnMouseRelease(std::shared_ptr<Vec2Data>) {};
};

struct IMouseGrabObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseGrabObject(std::shared_ptr<GrabData>) {};
};

struct IMouseWheelObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseWheelObject(std::shared_ptr<WheelOrderData>) {};
};

struct IMousePressObjectHandler : virtual IBaseEventHandler {
	virtual void OnMousePressObject(std::shared_ptr<MouseButtonData>) {};
};

struct IMousePressOutObjectHandler : virtual IBaseEventHandler {
	virtual void OnMousePressOutObject(std::shared_ptr<MouseButtonData>) {};
};

struct IMouseReleaseObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseReleaseObject(std::shared_ptr<MouseButtonData>) {};
};

struct IMouseEnterObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseEnterObject(std::shared_ptr<IBaseEventData>) {};
};

struct IMouseLeaveObjectHandler : virtual IBaseEventHandler {
	virtual void OnMouseLeaveObject(std::shared_ptr<IBaseEventData>) {};
};

struct IMouseEnterWindowHandler : virtual IBaseEventHandler {
	virtual void OnMouseEnterWindow(std::shared_ptr<IBaseEventData>) {};
};

struct IMouseLeaveWindowHandler : virtual IBaseEventHandler {
	virtual void OnMouseLeaveWindow(std::shared_ptr<IBaseEventData>) {};
};