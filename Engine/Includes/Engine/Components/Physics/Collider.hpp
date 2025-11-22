#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Events/EventController.hpp>
#include <Engine/Components/Physics/ColliderGroups.hpp>
#include <queue>

struct ENGINE_API Collider : GraphicComponent
{
	bool isTrigger{ false };
	bool triggerState{ false };

	std::shared_ptr<ColliderGroup> group{ColliderGroup::GetDefault()};

	static inline std::queue<CollisionInfoForTrigger> triggerQueue;
	static inline std::queue<std::pair<CollisionInfoForCollider, CollisionInfoForCollider>> collisionQueue;

	static void Calculate();

	static void OnDraftColliders(Draft& draft);


	CLASSREGISTER1(Collider)
	PATHFORCOMPONENT("Physics/")
	ADDBASES(GraphicComponent)
	DEFINEVAR(isTrigger)
	DEFINEVAR(triggerState)
	DEFINEVAR(group)
	CLASSREGISTER2
};