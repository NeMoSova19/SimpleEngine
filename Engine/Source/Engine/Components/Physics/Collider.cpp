#include <Engine/Components/Physics/Collider.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/Physics/Intersections.hpp>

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
		EventController::CallComponents<Component>(u.thisCollider->GetGameObject(), false, [&](std::shared_ptr<Component> comp) {comp->OnCollisionStay(u); });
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

}

void Collider::OnDraft(Draft& draft) {

	// Временное отображение WIP
	for (auto& info : collisionQueue._Get_container()) {
		draft.SetColor(RGBA::Red);
		
		draft.DrawCircle(info.thisCollider->GetGameObject()->transform->GetGlobalPosition(), 5, 16);
		draft.DrawRay(info.thisCollider->GetGameObject()->transform->GetGlobalPosition(), info.normal, info.depth);

		draft.SetColor(RGBA::Cyan);
		for (auto& cp : info.contactPoints) {
			draft.DrawCircle(cp, 5, 16);
		}
	}
};