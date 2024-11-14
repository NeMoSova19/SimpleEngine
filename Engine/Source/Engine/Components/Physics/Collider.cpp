#include <Engine/Components/Physics/Collider.hpp>
#include <Engine/Components/Physics/Intersections.hpp>

void Collider::Calculate() {
	EventController::CallComponentsPair<Collider>(
		[](std::shared_ptr<Collider> coll1, std::shared_ptr<Collider> coll2)
		{
			CollisionInfo collisionInfo = FindIntersection(coll1, coll2);



			if (collisionInfo.intersection) {
				coll1->OnCollision(collisionInfo);
				coll2->OnCollision(collisionInfo);
				//Logger::LogErrF("point1: ({}, {}) col2: {}", collisionInfo.pointA.x, collisionInfo.pointA.y, coll2->GetGameObject()->GetName1());
				collisionQueue.push(collisionInfo);
			}



		});

}

void Collider::OnDraft(Draft& draft) {
	draft.SetColor(RGBA::Red);

	while (!collisionQueue.empty()) {
		auto info = collisionQueue.front();
		collisionQueue.pop();
		draft.DrawCircle(info.pointA, 5, 16);
		draft.DrawCircle(info.pointB, 5, 16);
	}
};