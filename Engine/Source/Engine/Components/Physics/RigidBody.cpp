#include <Engine/Components/Physics/RigidBody.hpp>
#include <Engine/Core/ITransform.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Window/Time.hpp>

//void RigidBody::FixedUpdate()
//{
//	const float deltaTime = fixedUpdateTime.DeltaTimeSeconds();
//	auto tr = GetGameObject()->transform;
//	
//	// добавляем гравитационное ускорение
//	force += gravity * gravityScale;
//	// расстояние смещения = средняя скорость за кадр умноженная на время кадра
//	const Vector2 delta = (velocity + force * deltaTime / 2) * deltaTime;
//	// фиксируем конечную скорость в кадре
//	velocity += force * deltaTime;
//	// двигаем объекты (конвертируем метры в сантиметры движка)
//	tr->Move(delta*100);
//	// обнуляем все ускорения
//	force = Vector2::zero;
//
//}

void RigidBody::FixedUpdate()
{
    const float deltaTime = fixedUpdateTime.GetUpdateTime().count()/1000000000.f;// .DeltaTimeSeconds();
    auto& tr = GetGameObject()->transform;

    // добавляем гравитационное ускорение с учетом массы
    force += gravity * gravityScale * mass;

    // вычисляем ускорение a = F / m
    Vector2 acceleration = force / mass;

    // расстояние смещения = средняя скорость за кадр умноженная на время кадра
    const Vector2 delta = (velocity + acceleration * deltaTime / 2) * deltaTime;

    // фиксируем конечную скорость в кадре
    velocity += acceleration * deltaTime;

    // двигаем объекты (конвертируем метры в сантиметры движка)
    tr->Move(delta * 100);

    // обнуляем все силы
    force = Vector2::zero;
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

void RigidBody::NewVelocity(Vector2 vel)
{
    velocity = vel;
}
