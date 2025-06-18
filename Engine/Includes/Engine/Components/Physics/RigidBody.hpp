#pragma once
#include <Engine/Core/Vector2.hpp>
#include <Engine/Core/Component.hpp>

struct RigidBody : Component {

	// масса
	float mass{ 1.f };
	// скорость
	Vector2 velocity;
	// ускорение
	Vector2 force;

	const static inline Vector2 gravity{ 0, 10.f };
	float gravityScale{ 1.f };
	bool onGround{ false };

	void FixedUpdate() override;

	void AddForce(Vector2 force);
	void AddVelocity(Vector2 velocity);
	void NewDirection(Vector2 dirNormalized);
	void NewVelocity(Vector2 vel);

	CLASSREGISTER1(RigidBody)
		PATHFORCOMPONENT("Physics/")
	ADDBASES(RigidBody, Component)
	DEFINEVAR(RigidBody, mass)
	DEFINEVAR(RigidBody, velocity)
	DEFINEVAR(RigidBody, gravityScale)
	DEFINEVAR(RigidBody, force)
	CLASSREGISTER2(RigidBody)
};