#pragma once
#include <Engine/Events/Events.hpp>
#include <SFML/Window/Event.hpp>


struct VISUALIZER_DLL IEventKeyboard : virtual IEvent {

	static void CallOnKeyPress(GameObject* go, bool and_childs, sf::Event::KeyEvent __arg1__) {
		//GameObject::NeedDraw = true;
		Call<IEventKeyboard>(go, true,
			[](GameObject*) {},
			[](GameObject*) {},
			[&](std::shared_ptr<IEventKeyboard> e) {e->OnKeyPress(__arg1__); }
		);
	}
	static void CallOnKeyRelease(GameObject* go, bool and_childs, sf::Event::KeyEvent __arg1__) {
		//GameObject::NeedDraw = true;
		Call<IEventKeyboard>(go, true,
			[](GameObject*) {},
			[](GameObject*) {},
			[&](std::shared_ptr<IEventKeyboard> e) {e->OnKeyRelease(__arg1__); }
		);
	}
	static void CallOnTextEnter(GameObject* go, bool and_childs, sf::Event::TextEvent __arg1__) {
		//GameObject::NeedDraw = true;
		Call<IEventKeyboard>(go, true,
			[](GameObject*) {},
			[](GameObject*) {},
			[&](std::shared_ptr<IEventKeyboard> e) {e->OnTextEnter(__arg1__); }
		);
	}

protected:
	virtual void OnKeyPress(sf::Event::KeyEvent) {};
	virtual void OnKeyRelease(sf::Event::KeyEvent) {};
	virtual void OnTextEnter(sf::Event::TextEvent) {};
};