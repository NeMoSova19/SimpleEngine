#pragma once
#include <Engine/Events/Events.hpp>
#include <Engine/System/StandartTypes.hpp>
#include <Engine/System/SuperMouse.hpp>

struct VISUALIZER_DLL IEventMouse : virtual IEvent {

	static void CallOnMouseMove(); // Mmove, MenterObject, MleaveObject

	static void CallOnMouseWheel(Vector2 __arg1__);
	static bool NotInUsers(std::shared_ptr<GameObject> go);
	static void CallOnMousePress(MouseButton __arg1__);
	static void CallOnMouseRelease(MouseButton __arg1__);


	static void CallOnMouseEnterWindow() {
		//GameObject::NeedDraw = true;
		//CallR<IEventMouse>(GameObject::GetRoot(), true, [](IEventMouse* e) {e->OnMouseEnterWindow(); });
	}
	static void CallOnMouseLeaveWindow() {
		//GameObject::NeedDraw = true;
		//CallR<IEventMouse>(GameObject::GetRoot(), true, [](IEventMouse* e) {e->OnMouseLeaveWindow(); });
	}

	struct GrabData {
		Vector2 start_pos;
		Vector2 now_pos;
		Vector2 delta_frame;
	};

protected:
	/*
	PressOut
	DoubleClick
	*/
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

	static inline std::vector<std::weak_ptr<GameObject>> users;
	static inline std::weak_ptr<GameObject> now_user;
	static inline std::weak_ptr<GameObject> selected_user;

	static inline GrabData grabData{};
};