#include <Engine/Components/Physics/Collider.hpp>
#include <Engine/Components/Physics/Intersections.hpp>

void Collider::Calculate() {
	EventController::CallComponentsPair<Collider>(
		[](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
		{
			if (!coll1->isTrigger && !coll2->isTrigger) {
				CollisionInfo collisionInfo = FindCollision(coll1, coll2);
				if (collisionInfo.intersection) {

					// Из CollisionInfo получить CollisionInfoMore (рабочее название)
					// Там просчитывать направление, силу и т.д.
					// Отправлять в OnCollision

					coll1->OnCollision(collisionInfo);
					coll2->OnCollision(collisionInfo);
					
					// Временное отображение WIP
					collisionQueue.push(collisionInfo);
				}
			}
			else {
				if (IsIntersection(coll1, coll2)) {
					coll1->OnTrigger();
					coll2->OnTrigger();
				}
			}
		});

}

void Collider::OnDraft(Draft& draft) {
	draft.SetColor(RGBA::Red);

	// Временное отображение WIP
	while (!collisionQueue.empty()) {
		auto info = collisionQueue.front();
		collisionQueue.pop();
		draft.DrawCircle(info.pointA, 5, 16);
		draft.DrawCircle(info.pointB, 5, 16);
	}
};