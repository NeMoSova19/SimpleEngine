#pragma once
#include <Engine/Events/Events.hpp>
#include <SFML/Window/Event.hpp>

struct KeyData : IBaseEventData {
	sf::Event::KeyEvent key;
};

struct IEventKeyboard : virtual IBaseEventHandler {


	virtual void OnKeyPress(sf::Event::KeyEvent) {};
	virtual void OnKeyRelease(sf::Event::KeyEvent) {};
	virtual void OnTextEnter(sf::Event::TextEvent) {};
};



struct IKeyboardPressHandler : virtual IBaseEventHandler {
	virtual void OnKeyPress(std::shared_ptr<IBaseEventData>) = 0;
};

struct IKeyboardReleaseHandler : virtual IBaseEventHandler {
	virtual void OnKeyRelease(std::shared_ptr<KeyData>) = 0;
};

struct IKeyboardTextEnterHandler : virtual IBaseEventHandler {
	virtual void OnTextEnter(std::shared_ptr<KeyData>) = 0;
};