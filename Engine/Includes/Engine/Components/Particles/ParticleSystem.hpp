#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Core/Color.hpp>
#include <Engine/Core/Vector2.hpp>

//struct ParticleItem {
//	Vector2 pos;
//	float lifeTime{ 0 };
//};

struct ParticleItem {
    Vector2 pos;             // Позиция частицы
    Vector2 velocity;        // Скорость частицы
    float lifeTime{ 0 };     // Время жизни частицы
    float maxLifeTime{ 1 };  // Максимальное время жизни частицы
    RGBA color;              // Цвет частицы
    float alpha{ 1.0f };     // Прозрачность частицы
};


struct ParticleSystem : virtual GraphicComponent  
{	
	void OnDraft(Draft&) override;

	void SetCount(size_t cnt);

	void FixedUpdate() override;

private:
	std::vector<ParticleItem> particles;

	CLASSREGISTER1(ParticleSystem)
		PATHFORCOMPONENT("Particles/")
	ADDBASES(ParticleSystem, GraphicComponent)
	CLASSREGISTER2(ParticleSystem)
};