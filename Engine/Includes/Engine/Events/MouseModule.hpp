#pragma once
#include <Engine/Events/Event.hpp>
#include <Engine/Events/IEventMouse.hpp>
//#include <Engine/Components/Camera/Camera.hpp>
#include <Engine/Events/Delegate.hpp>
#include <Engine/Core/GameObject.hpp>

struct Window;

struct ENGINE_API MouseModule
{
	friend Window;

	static Vector2 GetMouseWindowPos();
	static Vector2 GetMouseGlobalPos();

	static void SetMouseWindowPos(Vector2i pos);
	static void SetMouseGlobalPos(Vector2i pos);

	static void CallMouseWheelScrolled (Event::MouseWheelEvent e);
	static void CallMouseButtonPressed (Event::MouseButtonEvent e);
	static void CallMouseButtonReleased (Event::MouseButtonEvent e);
	static void CallMouseMoved (Event::MouseMoveEvent e);
	static void CallMouseEntered (intptr_t hWnd);
	static void CallMouseLeft ();
	static void UpdateLogic();
	static void Init();

	static void Lock();
	static void Unlock();

	static std::list<std::weak_ptr<GameObject>> CastPointer();

	static inline Delegate<void(MouseData)> onMousePress;
	static inline Delegate<void(MouseData)> onMouseRelease;
	static inline Delegate<void(MouseData)> onMouseWheel;
	static inline Delegate<void(MouseData)> onMouseMove;
	static inline Delegate<void(MouseData)> onMouseEnterWindow;
	static inline Delegate<void(MouseData)> onMouseLeftWindow;

private:
	static void SetNewPosition(Vector2 newPos);
	static inline Vector2 newPosition;

	static void RefindUsers();
	static bool NotInUsers(std::shared_ptr<GameObject> go);

	static inline bool isLocked;
	static inline bool wasEdited{ false };
	//static inline std::stack<bool> isLocked;

	static inline intptr_t hwnd{ 0 };
	static inline MouseData mouseData;
	static inline bool outWindow;

	//static inline std::vector<std::weak_ptr<GameObject>> users;
	//static inline std::weak_ptr<GameObject> now_user;
	//static inline std::weak_ptr<GameObject> selected_user;

	static inline std::list<std::weak_ptr<GameObject>> foundUsers;

	// хранить все найденные объекты
	// если мышь сдвинулась, то объекты уже не валидны, но мы не перерассчитываем!
	// если произведен клик или скрол, то начинаем поиск объектов и делаем флаг валидным
	// если произошел клик или скролл и при этом флаг валидный то вызываем действие к уже найденным объектам

	// добавить событие клик onClick которое сработает при быстром нажатии
	// добавить событие клик onHold которое сработает при долгом нажатии
};