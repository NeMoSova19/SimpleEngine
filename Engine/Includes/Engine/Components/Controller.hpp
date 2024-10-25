#pragma once
#include <Engine/System/Component.hpp>
#include <Engine/System/GameObject.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Events/KeyboardModule.hpp>

struct Controller : virtual public Base<Controller>, public Component,
	public IKeyboardAnyKeysHandler 
{
	void OnAnyKeysPress(KeysData data) override
	{
		auto go = GetGameObject();
		if (data.keys.contains(sf::Keyboard::W)) {
			go->transform->MoveY(-5);
		}
		if (data.keys.contains(sf::Keyboard::A)) {
			go->transform->MoveX(-5);
		}
		if (data.keys.contains(sf::Keyboard::S)) {
			go->transform->MoveY(5);
		}
		if (data.keys.contains(sf::Keyboard::D)) {
			go->transform->MoveX(5);
		}
	}
};

struct Controller2 : virtual public Base<Controller2>, public Component,
	public IKeyboardAnyKeysHandler 
{
	void OnAnyKeysPress(KeysData data) override
	{
		auto go = GetGameObject();
		if (data.keys.contains(sf::Keyboard::Up)) {
			go->transform->MoveY(-5);
		}
		if (data.keys.contains(sf::Keyboard::Left)) {
			go->transform->MoveX(-5);
		}
		if (data.keys.contains(sf::Keyboard::Down)) {
			go->transform->MoveY(5);
		}
		if (data.keys.contains(sf::Keyboard::Right)) {
			go->transform->MoveX(5);
		}
	}
};