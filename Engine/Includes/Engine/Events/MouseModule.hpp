#pragma once
#include <Engine/Events/IEventMouse.hpp>


struct MouseModule {

	static void CallMouseWheelMoved(sf::Event e) {}
	static void CallMouseWheelScrolled (sf::Event e) {}
	static void CallMouseButtonPressed (sf::Event e) {}
	static void CallMouseButtonReleased (sf::Event e) {}
	static void CallMouseMoved (sf::Event e) {}
	static void CallMouseEntered (sf::Event e) {}
	static void CallMouseLeft (sf::Event e) {}

	static inline std::vector<std::weak_ptr<GameObject>> users;
	static inline std::weak_ptr<GameObject> now_user;
	static inline std::weak_ptr<GameObject> selected_user;
};