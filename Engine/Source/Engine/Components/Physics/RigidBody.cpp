#include <Engine/Components/Physics/RigidBody.hpp>
#include <Engine/System/Time.hpp>
#include <Engine/Components/2D/Transform.hpp>

void RigidBody::FixedUpdate()
{
	const float deltaTime = fixedUpdateTime.DeltaTime().count() / 1000000000.f;
	force += gravity * gravityScale * mass;
	velocity += force / mass * deltaTime;
	GetGameObject()->transform->Move(velocity * deltaTime);
	force = Vector2::zero;
}

void RigidBody::AddForce(Vector2 force)
{
	this->force += force;
}
