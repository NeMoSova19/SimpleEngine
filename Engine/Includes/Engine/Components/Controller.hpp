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
		Vector2 dir = { -1.f * data.keys.contains(sf::Keyboard::A) + 1.f * data.keys.contains(sf::Keyboard::D), -1.f * data.keys.contains(sf::Keyboard::W) + 1.f * data.keys.contains(sf::Keyboard::S) };
		if (dir.is_zero()) return;

		dir.normalize();
		dir *= 5;
		go->transform->Move(dir);
	}
};

struct Controller2 : virtual public Base<Controller2>, public Component,
	public IKeyboardAnyKeysHandler 
{
	void OnAnyKeysPress(KeysData data) override
	{
		auto go = GetGameObject();
		Vector2 dir = { -1.f * data.keys.contains(sf::Keyboard::Left) + 1.f * data.keys.contains(sf::Keyboard::Right), -1.f * data.keys.contains(sf::Keyboard::Up) + 1.f * data.keys.contains(sf::Keyboard::Down) };
		if (dir.is_zero()) return;

		dir.normalize();
		dir *= 5;
		go->transform->Move(dir);
	}
};