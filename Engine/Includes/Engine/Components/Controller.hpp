#pragma once
#include <Engine/System/Component.hpp>
#include <Engine/System/GameObject.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Events/KeyboardModule.hpp>

struct Controller : Component, IKeyboardPressHandler {

	TypeEventRegister<IKeyboardPressHandler> e1{ &IKeyboardPressHandler::OnKeyPress, this };

	// Унаследовано через IKeyboardPressHandler
	void OnKeyPress(std::shared_ptr<IBaseEventData> data) override
	{
		auto s = std::dynamic_pointer_cast<KeyData>(data);
		auto go = GetGameObject();
		switch (s->key.code)
		{
		case sf::Keyboard::W:
			go->transform->MoveY(-5);
			break;
		case sf::Keyboard::A:
			go->transform->MoveX(-5);
			break;
		case sf::Keyboard::S:
			go->transform->MoveY(5);
			break;
		case sf::Keyboard::D:
			go->transform->MoveX(5);
			break;
		}
	}
};

struct Controller2 : Component, IKeyboardPressHandler {

	TypeEventRegister<IKeyboardPressHandler> e1{ &IKeyboardPressHandler::OnKeyPress, this };

	// Унаследовано через IKeyboardPressHandler
	void OnKeyPress(std::shared_ptr<IBaseEventData> data) override
	{
		auto s = std::dynamic_pointer_cast<KeyData>(data);
		auto go = GetGameObject();
		switch (s->key.code)
		{
		case sf::Keyboard::Up:
			go->transform->MoveY(-5);
			break;
		case sf::Keyboard::Left:
			go->transform->MoveX(-5);
			break;
		case sf::Keyboard::Down:
			go->transform->MoveY(5);
			break;
		case sf::Keyboard::Right:
			go->transform->MoveX(5);
			break;
		}
	}
};