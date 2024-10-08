#pragma once
#include <Engine/Events/IEventKeyboard.hpp>
#include <Engine/Events/EventController.hpp>

struct KeyboardModule {

	static void CallTextEntered(sf::Event e) {}
	static void CallKeyPressed(sf::Event e) 
	{
		auto d = std::make_shared<KeyData>();
		d->key = e.key;
		EventController::RaiseEvent<IKeyboardPressHandler>(d);
	}
	static void CallKeyReleased(sf::Event e) {}

};