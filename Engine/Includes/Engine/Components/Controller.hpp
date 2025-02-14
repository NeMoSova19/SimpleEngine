#pragma once
#include <Engine/System/Component.hpp>
#include <Engine/System/GameObject.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Events/KeyboardModule.hpp>
#include <Engine/System/Time.hpp>

struct ControllerWASD : public Component,
	public IKeyboardPressHandler,
	public IKeyboardReleaseHandler
{
	void FixedUpdate() override {
		auto go = GetGameObject();
		Vector2 dir{ dirs[2] * (-1.f) + dirs[3] * 1.f,dirs[0] * (-1.f) + dirs[1] * 1.f };

		if (dir == Vector2::zero) return;

		go->transform->Move(dir.SetNormalize() * (fixedUpdateTime.GetUpdateTimeNow().count() / 1000000000.f) * speed);
	}

	void OnKeyPress(KeyData kd) override {

		switch (kd.code)
		{
		case sf::Keyboard::W: dirs[0] = true; break;
		case sf::Keyboard::S: dirs[1] = true; break;
		case sf::Keyboard::A: dirs[2] = true; break;
		case sf::Keyboard::D: dirs[3] = true; break;
		}

	}

	void OnKeyRelease(KeyData kd) override {
		switch (kd.code)
		{
		case sf::Keyboard::W: dirs[0] = false; break;
		case sf::Keyboard::S: dirs[1] = false; break;
		case sf::Keyboard::A: dirs[2] = false; break;
		case sf::Keyboard::D: dirs[3] = false; break;
		}
	}

	bool dirs[4] = {0, 0, 0, 0};
	float speed = 500.f;
	
	CLASSREGISTER1(ControllerWASD)
	ADDBASE(Component)
	DEFINEVAR(ControllerWASD, speed)
	CLASSREGISTER2()
};

struct ControllerArrow : ControllerWASD
{
	void Awake() override {
		speed = 700.f;
	}

	void OnKeyPress(KeyData kd) override {

		switch (kd.code)
		{
		case sf::Keyboard::Up: dirs[0] = true; break;
		case sf::Keyboard::Down: dirs[1] = true; break;
		case sf::Keyboard::Left: dirs[2] = true; break;
		case sf::Keyboard::Right: dirs[3] = true; break;
		}

	}

	void OnKeyRelease(KeyData kd) override {
		switch (kd.code)
		{
		case sf::Keyboard::Up: dirs[0] = false; break;
		case sf::Keyboard::Down: dirs[1] = false; break;
		case sf::Keyboard::Left: dirs[2] = false; break;
		case sf::Keyboard::Right: dirs[3] = false; break;
		}
	}

	CLASSREGISTER1(ControllerArrow)
	ADDBASE(ControllerWASD)
	CLASSREGISTER2()
};

struct ControllerTFGH : ControllerWASD
{
	void Awake() override {
		speed = 700.f;
	}

	void OnKeyPress(KeyData kd) override {

		switch (kd.code)
		{
		case sf::Keyboard::T: dirs[0] = true; break;
		case sf::Keyboard::G: dirs[1] = true; break;
		case sf::Keyboard::F: dirs[2] = true; break;
		case sf::Keyboard::H: dirs[3] = true; break;
		}

	}

	void OnKeyRelease(KeyData kd) override {
		switch (kd.code)
		{
		case sf::Keyboard::T: dirs[0] = false; break;
		case sf::Keyboard::G: dirs[1] = false; break;
		case sf::Keyboard::F: dirs[2] = false; break;
		case sf::Keyboard::H: dirs[3] = false; break;
		}
	}

	CLASSREGISTER1(ControllerTFGH)
	ADDBASE(ControllerWASD)
	CLASSREGISTER2()
};


struct ControllerIJKL : ControllerWASD
{
	void Awake() override {
		speed = 700.f;
	}

	void OnKeyPress(KeyData kd) override {

		switch (kd.code)
		{
		case sf::Keyboard::I: dirs[0] = true; break;
		case sf::Keyboard::K: dirs[1] = true; break;
		case sf::Keyboard::J: dirs[2] = true; break;
		case sf::Keyboard::L: dirs[3] = true; break;
		}

	}

	void OnKeyRelease(KeyData kd) override {
		switch (kd.code)
		{
		case sf::Keyboard::I: dirs[0] = false; break;
		case sf::Keyboard::K: dirs[1] = false; break;
		case sf::Keyboard::J: dirs[2] = false; break;
		case sf::Keyboard::L: dirs[3] = false; break;
		}
	}

	CLASSREGISTER1(ControllerIJKL)
	ADDBASE(ControllerWASD)
	CLASSREGISTER2()
};

#include <Engine/Components/Physics/RigidBody.hpp>

struct ControllerADJump : ControllerWASD
{
	void Awake() override {
		speed = 700.f;
	}

	void OnKeyPress(KeyData kd) override {

		switch (kd.code)
		{
		case sf::Keyboard::W: 
		{
			if (GetGameObject()->HasComponent<RigidBody>()) {
				GetGameObject()->GetComponent<RigidBody>()->AddVelocity({ 0,-5 });
			}
		}
			break;
		case sf::Keyboard::A: 
		{
			if (GetGameObject()->HasComponent<RigidBody>()) {
				GetGameObject()->GetComponent<RigidBody>()->AddVelocity({ -1,0 });
			}
		} break;
		case sf::Keyboard::D: 
		{
			if (GetGameObject()->HasComponent<RigidBody>()) {
				GetGameObject()->GetComponent<RigidBody>()->AddVelocity({ 1,0 });
			}
		} break;
		}

	}

	void OnKeyRelease(KeyData kd) override {
		//switch (kd.code)
		//{
		//case sf::Keyboard::A: 
		//{
		//	if (GetGameObject()->HasComponent<RigidBody>()) {
		//		GetGameObject()->GetComponent<RigidBody>()->AddVelocity({ 1,0 });
		//	}
		//} break;
		//case sf::Keyboard::D: 
		//{
		//	if (GetGameObject()->HasComponent<RigidBody>()) {
		//		GetGameObject()->GetComponent<RigidBody>()->AddVelocity({ -1,0 });
		//	}
		//} break;
		//}
	}

	CLASSREGISTER1(ControllerADJump)
	ADDBASE(ControllerWASD)
	CLASSREGISTER2()
};

struct Controller3 : public Component,
	public IKeyboardPressHandler,
	public IKeyboardReleaseHandler
{
	void FixedUpdate() override;

	void OnKeyPress(KeyData kd) override {

		switch (kd.code)
		{
		case sf::Keyboard::Left: dirs[0] = true; break;
		case sf::Keyboard::Right: dirs[1] = true; break;
		}

	}

	void OnKeyRelease(KeyData kd) override {
		switch (kd.code)
		{
		case sf::Keyboard::Left: dirs[0] = false; break;
		case sf::Keyboard::Right: dirs[1] = false; break;
		}
	}

	bool dirs[2] = { 0, 0 };
	float speed = 1.f;

	CLASSREGISTER1(Controller3)
	ADDBASE(Component)
	DEFINEVAR(Controller3, speed)
	CLASSREGISTER2()
};