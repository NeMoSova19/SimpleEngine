#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Events/EventController.hpp>

#include <queue>

struct Collider : GraphicComponent
{
	bool isTrigger{ false };
	bool triggerState{ false };

	static inline std::queue<CollisionInfoForTrigger> triggerQueue;
	static inline std::queue<std::pair<CollisionInfoForCollider, CollisionInfoForCollider>> collisionQueue;

	static void Calculate();

	static void OnDraftColliders(Draft& draft);

	CLASSREGISTER1(Collider)
	ADDBASES(Collider, GraphicComponent)
	DEFINEVAR(Collider, isTrigger)
	DEFINEVAR(Collider, triggerState)
	CLASSREGISTER2(Collider)
};