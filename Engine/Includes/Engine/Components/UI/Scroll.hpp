#pragma once
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/Component.hpp>
#include <Engine/System/Events.hpp>

class Scroll : public Component, public IEventMouse, public IEventOnEditable
{
	void OnMouseWheelObject(Vector2 d, size_t order) override {
		if (gameObject->transform->GetHeight() > gameObject->GetParent()->transform->GetHeight()) {
			gameObject->transform->MoveY(d.y * 10);
		}
	}
	void OnEditable(IEventOnEditable::State) override {
		if (gameObject->GetParent()) {
			if (gameObject->transform->GetHeight() > gameObject->GetParent()->transform->GetHeight()) {
				if (gameObject->transform->GetLocalY(Transform::Point::LD, Transform::Point::LD) < 0) {
					gameObject->transform->SetLocalY(0, Transform::Point::LD, Transform::Point::LD);
				}
				else if (gameObject->transform->GetLocalY(Transform::Point::LU, Transform::Point::LU) > 0) {
					gameObject->transform->SetLocalY(0, Transform::Point::LU, Transform::Point::LU);

				}
			}
		}
	}
};

