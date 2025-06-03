#include <Engine/Components/Physics/Collider.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/Physics/Intersections.hpp>
#include <Engine/Components/Physics/RigidBody.hpp>
#include <Engine/Debug/PerformanceProfiler.hpp>
#include <numbers>

Vector2 GetReflectedRay(Vector2 normal, Vector2 ray) {
	ray.SetNormalize();
	float cos_x = normal.DotProduct(ray); // cos угла между нормалью и падающим лучем
	float angle = std::acos(cos_x); // угол в радианах
	int znak = (normal.x * ray.y - normal.y * ray.x) < 0 ? -1 : 1; // узнаем в какую сторону требуется вертеть вектор

	if (angle > std::numbers::pi / 2) //
	{
		angle = std::abs(std::numbers::pi - angle);
	}
	angle *= znak; // изменяем угол по знаку

	Vector2 newNormal;
	newNormal.x = normal.x * cos(angle) - normal.y * sin(angle); // вращение вектора на новый угол
	newNormal.y = normal.x * sin(angle) + normal.y * cos(angle); //
	return newNormal;
}

//Vector2 GetReflectedRay(Vector2 normal, Vector2 ray) {
//	ray.SetNormalize();
//
//	return (normal + ray * 2) / 2;
//}

void Collider::Calculate() {

	collisionQueue = {};
	triggerQueue = {};

	{
		PerformanceProfiler pp("Physics::Collision");
		EventController::CallComponentsPairEx<Collider>(
			[&](size_t hash1, std::shared_ptr<Collider> coll1, size_t hash2, std::shared_ptr<Collider> coll2)
			{
				if (!coll1->isTrigger && !coll2->isTrigger) {
					//PerformanceProfiler pp("Physics::FindCollision")
					if (coll1->group->GetList().contains(coll2->group->GetName()) == coll1->group->IsWhiteList()) FindCollision(hash1, coll1, hash2, coll2);
				}
				else {
					IsIntersection(hash1, coll1, hash2, coll2);
				}
			}
		);
	}

	{
		PerformanceProfiler pp("Physics::Solver");
		// Коэффициенты (можно вынести в материалы объектов)
		float cor = 0.65f;      // 1 - идеальный отскок, 0 - полная остановка
		float friction = 0.9f;  // 1 - нет трения, 0 - полная потеря касательной скорости
		float positionCorrection = 0.8f; // Коэффициент коррекции (0.5-0.8)

		for (auto& [A, B] : collisionQueue._Get_container()) {
			auto go_A = A.thisCollider->GetGameObject();
			auto go_B = B.thisCollider->GetGameObject();

			if (go_A->HasComponent<RigidBody>() && go_B->HasComponent<RigidBody>()) {
				auto rb_A = go_A->GetComponent<RigidBody>();
				auto rb_B = go_B->GetComponent<RigidBody>();

				auto m_A = rb_A->mass;
				auto m_B = rb_B->mass;

				auto v_A = rb_A->velocity;
				auto v_B = rb_B->velocity;

				auto n_A = A.normal;
				auto n_B = B.normal;

				// Разложение скоростей
				Vector2 v_A_n = n_A * (v_A.DotProduct(n_A));
				Vector2 v_A_t = v_A - v_A_n;

				Vector2 v_B_n = n_B * (v_B.DotProduct(n_B));
				Vector2 v_B_t = v_B - v_B_n;

				// Неупругий удар с учетом коэффициента восстановления
				Vector2 V_A_n = (v_A_n * (m_A - cor * m_B) + v_B_n * (1 + cor) * m_B) / (m_A + m_B);
				Vector2 V_B_n = (v_B_n * (m_B - cor * m_A) + v_A_n * (1 + cor) * m_A) / (m_A + m_B);

				// Применяем трение к касательным компонентам
				v_A_t *= friction;
				v_B_t *= friction;

				// Итоговые скорости
				Vector2 V_A = V_A_n + v_A_t;
				Vector2 V_B = V_B_n + v_B_t;

				rb_A->NewVelocity(V_A);
				rb_B->NewVelocity(V_B);

				const Vector2 correction = A.normal * (A.depth / (m_A + m_B)) * positionCorrection;
				go_A->transform->Move(correction * m_B);
				go_B->transform->Move(-correction * m_A);
			}
			else if (go_A->HasComponent<RigidBody>()) {
				auto rb_A = go_A->GetComponent<RigidBody>();

				Vector2 v_A = rb_A->velocity;
				Vector2 n = A.normal;  // Нормаль коллизии

				// Разложение скорости A
				Vector2 v_A_n = n * (v_A.DotProduct(n));
				Vector2 v_A_t = v_A - v_A_n;

				// Учет упругости (B считается статичным с бесконечной массой)
				Vector2 V_A_n = v_A_n * (-cor);  // Отражение с коэффициентом

				// Применение трения
				v_A_t *= friction;

				rb_A->NewVelocity(V_A_n + v_A_t);
				go_A->transform->Move(A.normal * A.depth * positionCorrection);
			}
			else if (go_B->HasComponent<RigidBody>()) {
				auto rb_B = go_B->GetComponent<RigidBody>();

				Vector2 v_B = rb_B->velocity;
				Vector2 n = B.normal;  // Нормаль коллизии

				// Разложение скорости A
				Vector2 v_B_n = n * (v_B.DotProduct(n));
				Vector2 v_B_t = v_B - v_B_n;

				// Учет упругости (B считается статичным с бесконечной массой)
				Vector2 V_B_n = v_B_n * (-cor);  // Отражение с коэффициентом

				// Применение трения
				v_B_t *= friction;

				rb_B->NewVelocity(V_B_n + v_B_t);
				go_B->transform->Move(B.normal * B.depth * positionCorrection);
			}
			else {



			}

			EventController::CallComponents<Component>(go_A, false, [&](std::shared_ptr<Component> comp)
				{
					comp->OnCollisionStay(A);
				}
			);
			EventController::CallComponents<Component>(go_B, false, [&](std::shared_ptr<Component> comp)
				{
					comp->OnCollisionStay(B);
				}
			);
		}
	}
}


void Collider::OnDraftColliders(Draft& draft) {

	// Временное отображение WIP
	for (auto& [u, v] : collisionQueue._Get_container()) {
		draft.SetColor(RGBA::Red);

		if (!u.thisCollider->gameObject.expired())
		{
			draft.DrawCircle(u.thisCollider->GetGameObject()->transform->GetGlobalPosition(), 5, 16);
			draft.DrawRay(u.thisCollider->GetGameObject()->transform->GetGlobalPosition(), u.normal, u.depth);
		}

		draft.SetColor(RGBA::Cyan);
		for (auto& cp : u.contactPoints) {
			draft.DrawCircle(cp, 5, 16);
		}

		draft.SetColor(RGBA::Red);

		if (!v.thisCollider->gameObject.expired())
		{
			draft.DrawCircle(v.thisCollider->GetGameObject()->transform->GetGlobalPosition(), 5, 16);
			draft.DrawRay(v.thisCollider->GetGameObject()->transform->GetGlobalPosition(), v.normal, v.depth);
		}

		draft.SetColor(RGBA::Cyan);
		for (auto& cp : v.contactPoints) {
			draft.DrawCircle(cp, 5, 16);
		}
	}
};