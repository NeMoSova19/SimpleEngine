#include <Engine/Components/Particles/ParticleSystem.hpp>
#include <Engine/Window/Time.hpp>
#include <Engine/Core/Color.hpp>
#include <numbers>

void ParticleSystem::OnDraft(Draft& dr)
{
	dr.SetColor(RGBA::Red);
	//if (!particles.empty())
	//{
	//	Draft::Frame& frame = dr.GetRawFrame();
    //    frame.va = std::make_shared<Vertex2DArray>(particles.size(), PrimitiveType::Points);
    //
	//	for (size_t i = 0; i < particles.size(); i++)
	//	{
    //        (*frame.va)[i].position = particles[i].pos;
	//		//frame.va[i].color = RGBA::Red;
    //        (*frame.va)[i].color = particles[i].color;
	//	}
	//}
}

void ParticleSystem::SetCount(size_t cnt)
{
	particles.resize(cnt);
}

int rand(int min, int max) {
	return std::rand() % (max - min) + min;
}

void ParticleSystem::FixedUpdate() {
    float dt = fixedUpdateTime.DeltaTimeSeconds(); // Дельта времени для обновления

    for (size_t i = 0; i < particles.size(); i++) {
        // Обновляем позицию частицы (движение вверх)
        particles[i].pos += particles[i].velocity * dt;

        // Увеличиваем время жизни частицы
        particles[i].lifeTime += dt;

        // Меняем прозрачность в зависимости от времени жизни
        particles[i].alpha = 1.0f - (particles[i].lifeTime / particles[i].maxLifeTime);

        // Обновляем цвет частицы: от желтого -> красный -> черный
        float t = particles[i].lifeTime / particles[i].maxLifeTime;
        particles[i].color = RGBA::Lerp(RGBA::Yellow, RGBA::Red, t); // Линейная интерполяция цвета
        particles[i].color.a = static_cast<uint8_t>(particles[i].alpha); // Обновляем прозрачность

        // Если время жизни частицы истекло, возрождаем её
        if (particles[i].lifeTime >= particles[i].maxLifeTime) {
            // Увеличиваем ширину костра: начальная позиция по горизонтали x4
            particles[i].pos = Vector2(rand(-300, 301) / 10.f, 0);

            // Увеличиваем интенсивность движения вверх и случайное горизонтальное отклонение
            particles[i].velocity = Vector2(rand(-100, 101) / 10.f, -rand(200, 600) / 10.f);

            // Увеличиваем максимальное время жизни частиц
            particles[i].lifeTime = 0; // Сброс времени жизни
            particles[i].maxLifeTime = rand(2, 6) / 2.f; // Увеличенное время жизни

            particles[i].color = RGBA::Yellow; // Начальный цвет
            particles[i].alpha = 1.0f; // Полная прозрачность
        }
    }
}




//void ParticleSystem::FixedUpdate()
//{
//	static float cnt{ 0 };
//	float dt = fixedUpdateTime.DeltaTime().count() / 100000000000.f;
//	for (size_t i = 0; i < particles.size(); i++)
//	{
//		float angle = (float(i) / particles.size() + cnt) * 2 * std::numbers::pi_v<float>;
//		particles[i].pos += Vector2(std::cos(angle), sin(angle)) * (rand(100, 200) * dt);
//		particles[i].lifeTime += dt;
//		if (particles[i].lifeTime >= 1)
//		{
//			particles[i].pos = Vector2::zero;
//			particles[i].lifeTime = 0;
//		}
//	}
//	cnt += 0.007;
//}
