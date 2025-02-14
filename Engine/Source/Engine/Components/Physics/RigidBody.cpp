#include <Engine/Components/Physics/RigidBody.hpp>
#include <Engine/System/Time.hpp>
#include <Engine/Components/2D/Transform.hpp>

void RigidBody::FixedUpdate()
{
	const float deltaTime = fixedUpdateTime.DeltaTimeSeconds();
	auto tr = GetGameObject()->transform;
	
	// добавляем гравитационное ускорение
	force += gravity * gravityScale;
	// расстояние смещения = средняя скорость за кадр умноженная на время кадра
	const Vector2 delta = (velocity + force * deltaTime / 2) * deltaTime;
	// фиксируем конечную скорость в кадре
	velocity += force * deltaTime;
	// двигаем объекты (конвертируем метры в сантиметры движка)
	tr->Move(delta*100);
	// обнуляем все ускорения
	force = Vector2::zero;

	//if (tr->GetGlobalY() > 0) {
	//	tr->SetGlobalY(0);
	//	velocity.y = 0;
	//}
	//
	//std::cout << allTime << ' ' << tr->GetGlobalY() << '\n';

}

void RigidBody::AddForce(Vector2 force)
{
	this->force += force;
}

void RigidBody::AddVelocity(Vector2 velocity)
{
	this->velocity += velocity;
}

void RigidBody::NewDirection(Vector2 dirNormalized)
{
	this->velocity = dirNormalized * this->velocity.Length();
}