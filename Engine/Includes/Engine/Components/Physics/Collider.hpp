#pragma once
#include <Engine/System/Component.hpp>
#include <Engine/System/GameObject.hpp>
#include <Engine/Events/EventController.hpp>

struct Collider : GraphicComponent
{
	static void Calculate() {
		EventController::CallComponentsPair<Collider>(
			[](std::shared_ptr<Collider> col1, std::shared_ptr<Collider> col2)
			{
				Logger::LogErrF("col1: {}, col2: {}", col1->GetGameObject()->GetName1(), col2->GetGameObject()->GetName1());
			});

	}


};