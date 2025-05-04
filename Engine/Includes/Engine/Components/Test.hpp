#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Events/IEventMouse.hpp>
#include <Engine/Events/Subscribe.hpp>

struct Test : public virtual GraphicComponent
{
	void Awake() override;
	void OnMouseMove(MouseData);

	void OnDraft(Draft& draft) override;

private:
	Subscribe test_sub;
	Vector2 m_pos;

	EMPTYCLASSREGISTER(Test)
};