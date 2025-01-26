#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <Engine/System/Component.hpp>

struct RigidBody : Component {

	float mass{ 1.f };
	Vector2 velocity;
	Vector2 force;
	const static inline Vector2 gravity{ 0, 9.8f };
	float gravityScale{ 1.f };

	void FixedUpdate() override;

	void AddForce(Vector2 force);


};