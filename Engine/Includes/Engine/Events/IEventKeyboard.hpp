#pragma once
#include <Engine/Events/Events.hpp>
#include <SFML/Window/Event.hpp>


struct VISUALIZER_DLL IEventKeyboard : virtual IEvent {

	static void CallOnKeyPress(std::shared_ptr<GameObject> go, bool and_childs, sf::Event::KeyEvent __arg1__) {
		//GameObject::NeedDraw = true;
		Call<IEventKeyboard>(go, true,
			[](std::shared_ptr<GameObject>) {},
			[](std::shared_ptr<GameObject>) {},
			[&](std::shared_ptr<IEventKeyboard> e) {e->OnKeyPress(__arg1__); }
		);
	}
	static void CallOnKeyRelease(std::shared_ptr<GameObject> go, bool and_childs, sf::Event::KeyEvent __arg1__) {
		//GameObject::NeedDraw = true;
		Call<IEventKeyboard>(go, true,
			[](std::shared_ptr<GameObject>) {},
			[](std::shared_ptr<GameObject>) {},
			[&](std::shared_ptr<IEventKeyboard> e) {e->OnKeyRelease(__arg1__); }
		);
	}
	static void CallOnTextEnter(std::shared_ptr<GameObject> go, bool and_childs, sf::Event::TextEvent __arg1__) {
		//GameObject::NeedDraw = true;
		Call<IEventKeyboard>(go, true,
			[](std::shared_ptr<GameObject>) {},
			[](std::shared_ptr<GameObject>) {},
			[&](std::shared_ptr<IEventKeyboard> e) {e->OnTextEnter(__arg1__); }
		);
	}

protected:
	virtual void OnKeyPress(sf::Event::KeyEvent) {};
	virtual void OnKeyRelease(sf::Event::KeyEvent) {};
	virtual void OnTextEnter(sf::Event::TextEvent) {};
};