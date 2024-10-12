#pragma once
#include <Engine/Events/Events.hpp>
#include <SFML/Window/Event.hpp>
#include <unordered_set>

struct KeysData : IBaseEventData {
	std::unordered_set<sf::Keyboard::Key> keys;
};

struct KeyData : IBaseEventData , sf::Event::KeyEvent 
{
	KeyData& operator = (sf::Event::KeyEvent const& e) {
		(*dynamic_cast<sf::Event::KeyEvent*>(this)) = e;
		return *this;
	}
};

struct TextData : IBaseEventData {
	sf::Uint32 unicode;
};


struct IKeyboardPressHandler : virtual IBaseEventHandler {
	virtual void OnKeyPress(KeyData) = 0;
};

struct IKeyboardReleaseHandler : virtual IBaseEventHandler {
	virtual void OnKeyRelease(KeyData) = 0;
};

struct IKeyboardAnyKeysHandler : virtual IBaseEventHandler {
	virtual void OnAnyKeysPress(KeysData) = 0;
};

struct IKeyboardTextEnterHandler : virtual IBaseEventHandler {
	virtual void OnTextEnter(TextData) = 0;
};