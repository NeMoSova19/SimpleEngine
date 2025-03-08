#pragma once
#include <Engine/Events/IEventMouse.hpp>
#include <Engine/Components/Camera/Camera.hpp>



struct MouseModule {

	static Vector2 GetMouseWindowPos();
	static Vector2 GetMappedWindowPos();
	static void CallMouseWheelScrolled (sf::Event::MouseWheelScrollEvent e);
	static void CallMouseButtonPressed (sf::Event::MouseButtonEvent e);
	static void CallMouseButtonReleased (sf::Event::MouseButtonEvent e);
	static void CallMouseMoved (sf::Event::MouseMoveEvent e);
	static void CallMouseEntered ();
	static void CallMouseLeft ();
	static void UpdateLogic();
	static void Init();

	static std::vector<std::shared_ptr<GameObject>> CastPointer();

private:
	static void UpdateMove();
	static bool NotInUsers(std::shared_ptr<GameObject> go);

	static inline std::shared_ptr<Camera> cam{ nullptr };
	static inline MouseData mouseData;
	static inline bool outWindow;
	static inline bool isUpdated{ false };
	static inline std::unordered_map<MouseData::MouseButton, float> times; // отсчет для нажатых клавиш с момента нажатия

	static inline std::vector<std::weak_ptr<GameObject>> users;
	static inline std::weak_ptr<GameObject> now_user;
	static inline std::weak_ptr<GameObject> selected_user;
};