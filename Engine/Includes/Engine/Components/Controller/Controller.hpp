#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Core/ITransform.hpp>
#include <Engine/Events/KeyboardModule.hpp>
#include <Engine/Window/Time.hpp>

struct ENGINE_API ControllerWASD : public Component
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
	ADDBASES(Component)
	DEFINEVAR(speed)
	CLASSREGISTER2
};

struct ENGINE_API ControllerArrow : ControllerWASD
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
	ADDBASES(ControllerWASD)
	CLASSREGISTER2
};

struct ENGINE_API ControllerTFGH : ControllerWASD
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
	ADDBASES(ControllerWASD)
	CLASSREGISTER2
};


struct ENGINE_API ControllerIJKL : ControllerWASD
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
	ADDBASES(ControllerWASD)
	CLASSREGISTER2
};

#include <Engine/Components/Physics/RigidBody.hpp>

struct ENGINE_API ControllerADJump : public Component
{
	Subscribe controller_sub;

	void Awake() override {
		controller_sub += KeyboardModule::onKeyPress.Add(this, &ControllerADJump::OnKeyPress);
		controller_sub += KeyboardModule::onKeyRelease.Add(this, &ControllerADJump::OnKeyRelease);
	}

	void FixedUpdate() override {
		if (!(dirs[0] || dirs[1] || dirs[2])) return;

		auto go = GetGameObject();

		if (!go->HasComponent<RigidBody>()) return;

		auto rb = go->GetComponent<RigidBody>();
		
		rb->AddForce(Vector2(dirs[0] * (-1.f) + dirs[1] * 1.f, 0.f) * speed);
		rb->AddForce(Vector2(0, dirs[2] * (-1.f)) * speed);
	}

	virtual void OnKeyPress(KeyData kd) {

		switch (kd.code)
		{
		case Keyboard::Key::A: dirs[0] = true; break;
		case Keyboard::Key::D: dirs[1] = true; break;
		case Keyboard::Key::Space: dirs[2] = true; break;
		}

	}

	virtual void OnKeyRelease(KeyData kd) {
		switch (kd.code)
		{
		case Keyboard::Key::A: dirs[0] = false; break;
		case Keyboard::Key::D: dirs[1] = false; break;
		case Keyboard::Key::Space: dirs[2] = false; break;
		}
	}

	bool dirs[3] = { 0, 0, 0 };
	float speed = 700.f;

	CLASSREGISTER1(ControllerADJump)
		PATHFORCOMPONENT("Input/")
	ADDBASES(Component)
	DEFINEVAR(speed)
	CLASSREGISTER2
};

struct ENGINE_API Controller3 : public Component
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
	ADDBASES(Component)
	DEFINEVAR(speed)
	CLASSREGISTER2
};