#include "Test.hpp"
#include <Engine/Components/Camera/Camera.hpp>
#include <Engine/Events/MouseModule.hpp>

void Test::Awake() {
	test_sub += MouseModule::onMouseMove.Add(this, &Test::OnMouseMove);
}

void Test::OnDraft(Draft& draft)
{
	draft.SetColor(RGBA::Red);
	draft.DrawCircle({ 0,0 }, 50.f);
	draft.SetColor(RGBA::Green);
	draft.DrawRect({ 0,0 }, { 70,35 });
}

void Test::OnMouseMove(MouseData md)
{
	m_pos = md.windowPosition;
}
