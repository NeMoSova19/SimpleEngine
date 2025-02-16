#include <Engine/Components/Physics/Collider.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/Physics/Intersections.hpp>
#include <Engine/Components/Physics/RigidBody.hpp>
#include <numbers>

std::unordered_map<size_t, std::unordered_map<size_t, bool>> info;

//std::pair<size_t, size_t> GetKeyForMap(std::shared_ptr<GameObject> go1, std::shared_ptr<GameObject> go2) {
//	if (size_t(go1.get()) < size_t(go2.get())) {
//		return { size_t(go1.get()), size_t(go2.get()) };
//	}
//	return { size_t(go2.get()), size_t(go1.get()) };
//}

void Collider::Calculate() {
		collisionQueue = {};
		triggerQueue = {};

		EventController::CallComponentsPair<Collider>(
			[](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
			{
				if (!coll1->isTrigger && !coll2->isTrigger) {
					FindCollision(coll1, coll2);
				}
				else {
					IsIntersection(coll1, coll2);
				}
			});

		for (auto& u : collisionQueue._Get_container()) {
			auto go = u.thisCollider->GetGameObject();
			if (go->HasComponent<RigidBody>()) {
				auto rb = go->GetComponent<RigidBody>();

				float speed = rb->velocity.Length();
				Vector2 normal = rb->velocity / speed;
				float cos_x = u.normal.DotProduct(normal);
				float angle = std::acos(cos_x);
				int znak = (u.normal.x * rb->velocity.y - u.normal.y * rb->velocity.x) < 0 ? -1 : 1;

				if (angle > std::numbers::pi / 2)
				{
					angle = std::abs(std::numbers::pi - angle);
				}
				angle *= znak;

				Vector2 newNormal;
				normal = u.normal;
				newNormal.x = normal.x * cos(angle) - normal.y * sin(angle);
				newNormal.y = normal.x * sin(angle) + normal.y * cos(angle);


				rb->NewDirection(newNormal);
			}
			EventController::CallComponents<Component>(go, false, [&](std::shared_ptr<Component> comp)
				{
					comp->OnCollisionStay(u);
				});
		}
}


	//if (collisionInfo.intersection) {
	//
	//	// Из CollisionInfo получить CollisionInfoMore (рабочее название)
	//	// Там просчитывать направление, силу и т.д.
	//	// Отправлять в OnCollision
	//	collisionQueue.push(collisionInfo);
	//
	//	EventController::CallComponents<Component>(coll1->GetGameObject(), false, [&](std::shared_ptr<Component> comp) {comp->OnCollision(collisionInfo); });
	//	EventController::CallComponents<Component>(coll2->GetGameObject(), false, [&](std::shared_ptr<Component> comp) {comp->OnCollision(collisionInfo); });
	//
	//	// Временное отображение WIP
	//}
	


	//size_t
	//	go1_id = size_t(coll1->GetGameObject().get()),
	//	go2_id = size_t(coll2->GetGameObject().get());
	//
	//if ())
	//{
	//	IntersectionInfo info1(CollisionType::Stay, coll2->GetGameObject());
	//	IntersectionInfo info2(CollisionType::Stay, coll1->GetGameObject());
	//
	//
	//	if (!info.contains(go1_id) || info.contains(go1_id) && !info[go1_id].contains(go2_id))
	//	{
	//		info1.type = CollisionType::Enter;
	//		info2.type = CollisionType::Enter;
	//		info[go1_id][go2_id] = true;
	//		if (coll1->isTrigger)
	//			coll1->triggerState = true;
	//		if (coll2->isTrigger)
	//			coll2->triggerState = true;
	//	}
	//
	//	if (coll1->isTrigger)
	//		EventController::CallComponents<Component>(coll1->GetGameObject(), false, [&](std::shared_ptr<Component> comp) {comp->OnTrigger(info1); });
	//	if (coll2->isTrigger)
	//		EventController::CallComponents<Component>(coll2->GetGameObject(), false, [&](std::shared_ptr<Component> comp) {comp->OnTrigger(info2); });
	//			}
	//else
	//{
	//	IntersectionInfo info1(CollisionType::Exit, coll2->GetGameObject());
	//	IntersectionInfo info2(CollisionType::Exit, coll1->GetGameObject());
	//
	//	if (info.contains(go1_id) && info[go1_id].contains(go2_id)) {
	//		info[go1_id].erase(go2_id);
	//		coll1->triggerState = false;
	//		coll2->triggerState = false;
	//
	//		if (coll1->isTrigger)
	//			EventController::CallComponents<Component>(coll1->GetGameObject(), false, [&](std::shared_ptr<Component> comp) {comp->OnTrigger(info1); });
	//		if (coll2->isTrigger)
	//			EventController::CallComponents<Component>(coll2->GetGameObject(), false, [&](std::shared_ptr<Component> comp) {comp->OnTrigger(info2); });
	//	}
	//
	//}

void Collider::OnDraftColliders(Draft& draft) {

	// Временное отображение WIP
	for (auto& info : collisionQueue._Get_container()) {
		draft.SetColor(RGBA::Red);

		if (!info.thisCollider->gameObject.expired())
		{
			draft.DrawCircle(info.thisCollider->GetGameObject()->transform->GetGlobalPosition(), 5, 16);
			draft.DrawRay(info.thisCollider->GetGameObject()->transform->GetGlobalPosition(), info.normal, info.depth);
		}

		draft.SetColor(RGBA::Cyan);
		for (auto& cp : info.contactPoints) {
			draft.DrawCircle(cp, 5, 16);
		}
	}
};