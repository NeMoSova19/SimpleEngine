#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Events/KeyboardModule.hpp>
#include <Engine/Window/Time.hpp>

struct ControllerWASD : public Component
{
	Subscribe controller_sub;

	void Awake() override {
		controller_sub += KeyboardModule::onKeyPress.Add(this, &ControllerWASD::OnKeyPress);
		controller_sub += KeyboardModule::onKeyRelease.Add(this, &ControllerWASD::OnKeyRelease);
	}

	void FixedUpdate() override {
		auto go = GetGameObject();
		Vector2 dir{ dirs[2] * (-1.f) + dirs[3] * 1.f,dirs[0] * (-1.f) + dirs[1] * 1.f };

		if (dir == Vector2::zero) return;

		go->transform->Move(dir.SetNormalize() * (fixedUpdateTime.GetUpdateTimeNow().count() / 1000000000.f) * speed);
	}

	virtual void OnKeyPress(KeyData kd) {

		switch (kd.code)
		{
		case Keyboard::Key::W: dirs[0] = true; break;
		case Keyboard::Key::S: dirs[1] = true; break;
		case Keyboard::Key::A: dirs[2] = true; break;
		case Keyboard::Key::D: dirs[3] = true; break;
		}

	}

	virtual void OnKeyRelease(KeyData kd) {
		switch (kd.code)
		{
		case Keyboard::Key::W: dirs[0] = false; break;
		case Keyboard::Key::S: dirs[1] = false; break;
		case Keyboard::Key::A: dirs[2] = false; break;
		case Keyboard::Key::D: dirs[3] = false; break;
		}
	}

	bool dirs[4] = {0, 0, 0, 0};
	float speed = 500.f;
	
	CLASSREGISTER1(ControllerWASD)
		PATHFORCOMPONENT("Input/")
	ADDBASES(ControllerWASD, Component)
	DEFINEVAR(ControllerWASD, speed)
	CLASSREGISTER2(ControllerWASD)
};

struct ControllerArrow : ControllerWASD
{
	void Awake() override {
		speed = 700.f;
	}


	void OnKeyPress(KeyData kd) override {

		switch (kd.code)
		{
		case Keyboard::Key::Up: dirs[0] = true; break;
		case Keyboard::Key::Down: dirs[1] = true; break;
		case Keyboard::Key::Left: dirs[2] = true; break;
		case Keyboard::Key::Right: dirs[3] = true; break;
		}

	}

	void OnKeyRelease(KeyData kd) override {
		switch (kd.code)
		{
		case Keyboard::Key::Up: dirs[0] = false; break;
		case Keyboard::Key::Down: dirs[1] = false; break;
		case Keyboard::Key::Left: dirs[2] = false; break;
		case Keyboard::Key::Right: dirs[3] = false; break;
		}
	}

	CLASSREGISTER1(ControllerArrow)
		PATHFORCOMPONENT("Input/")
	ADDBASES(ControllerArrow, ControllerWASD)
	CLASSREGISTER2(ControllerArrow)
};

struct ControllerTFGH : ControllerWASD
{
	void Awake() override {
		speed = 700.f;
	}

	void OnKeyPress(KeyData kd) override {

		switch (kd.code)
		{
		case Keyboard::Key::T: dirs[0] = true; break;
		case Keyboard::Key::G: dirs[1] = true; break;
		case Keyboard::Key::F: dirs[2] = true; break;
		case Keyboard::Key::H: dirs[3] = true; break;
		}

	}

	void OnKeyRelease(KeyData kd) override {
		switch (kd.code)
		{
		case Keyboard::Key::T: dirs[0] = false; break;
		case Keyboard::Key::G: dirs[1] = false; break;
		case Keyboard::Key::F: dirs[2] = false; break;
		case Keyboard::Key::H: dirs[3] = false; break;
		}
	}

	CLASSREGISTER1(ControllerTFGH)
		PATHFORCOMPONENT("Input/")
	ADDBASES(ControllerTFGH, ControllerWASD)
	CLASSREGISTER2(ControllerTFGH)
};


struct ControllerIJKL : ControllerWASD
{
	void Awake() override {
		speed = 700.f;
	}

	void OnKeyPress(KeyData kd) override {

		switch (kd.code)
		{
		case Keyboard::Key::I: dirs[0] = true; break;
		case Keyboard::Key::K: dirs[1] = true; break;
		case Keyboard::Key::J: dirs[2] = true; break;
		case Keyboard::Key::L: dirs[3] = true; break;
		}

	}

	void OnKeyRelease(KeyData kd) override {
		switch (kd.code)
		{
		case Keyboard::Key::I: dirs[0] = false; break;
		case Keyboard::Key::K: dirs[1] = false; break;
		case Keyboard::Key::J: dirs[2] = false; break;
		case Keyboard::Key::L: dirs[3] = false; break;
		}
	}

	CLASSREGISTER1(ControllerIJKL)
		PATHFORCOMPONENT("Input/")
	ADDBASES(ControllerIJKL, ControllerWASD)
	CLASSREGISTER2(ControllerIJKL)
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
		case Keyboard::Key::W:
		{
			if (GetGameObject()->HasComponent<RigidBody>()) {
				GetGameObject()->GetComponent<RigidBody>()->AddVelocity({ 0,-5 });
			}
		}
			break;
		case Keyboard::Key::A:
		{
			if (GetGameObject()->HasComponent<RigidBody>()) {
				GetGameObject()->GetComponent<RigidBody>()->AddVelocity({ -1,0 });
			}
		} break;
		case Keyboard::Key::D:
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
		PATHFORCOMPONENT("Input/")
	ADDBASES(ControllerADJump, ControllerWASD)
	CLASSREGISTER2(ControllerADJump)
};

struct Controller3 : public Component
{
	Subscribe controller_sub;

	void Awake() override {
		controller_sub += KeyboardModule::onKeyPress.Add(this, &Controller3::OnKeyPress);
		controller_sub += KeyboardModule::onKeyRelease.Add(this, &Controller3::OnKeyRelease);
	}

	void FixedUpdate() override;

	void OnKeyPress(KeyData kd) {

		switch (kd.code)
		{
		case Keyboard::Key::Left: dirs[0] = true; break;
		case Keyboard::Key::Right: dirs[1] = true; break;
		}
	}

	void OnKeyRelease(KeyData kd) {
		switch (kd.code)
		{
		case Keyboard::Key::Left: dirs[0] = false; break;
		case Keyboard::Key::Right: dirs[1] = false; break;
		}
	}

	bool dirs[2] = { 0, 0 };
	float speed = 1.f;

	CLASSREGISTER1(Controller3)
		PATHFORCOMPONENT("Input/")
	ADDBASES(Controller3, Component)
	DEFINEVAR(Controller3, speed)
	CLASSREGISTER2(Controller3)
};