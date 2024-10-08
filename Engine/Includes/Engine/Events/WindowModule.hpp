#pragma once
#include <Engine/Window/Windower.hpp>

struct WindowModule {

	static void CallClosed(sf::Event e) {
		Windower::Close();
	}
	static void CallResized(sf::Event e) {}
	static void CallLostFocus(sf::Event e) {}
	static void CallGainedFocus(sf::Event e) {}

};