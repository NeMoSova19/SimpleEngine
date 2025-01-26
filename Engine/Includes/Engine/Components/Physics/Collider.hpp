#pragma once
#include <Engine/System/Component.hpp>
#include <Engine/System/GameObject.hpp>
#include <Engine/Events/EventController.hpp>

#include <queue>

struct Collider : GraphicComponent, virtual Object
{
	bool isTrigger{ false };
	bool triggerState{ false };

	static inline std::queue<CollisionInfoForTrigger> triggerQueue;
	static inline std::queue<CollisionInfoForCollider> collisionQueue;

	static void Calculate();

	void OnDraft(Draft& draft) override;

	EMPTYCLASSREGISTER(Collider);
};