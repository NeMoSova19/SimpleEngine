#pragma once
#include <Engine/Events/IEventWindow.hpp>

struct WindowModule 
{

	static void CallClosed(sf::Event e) {
		EventController::ExecuteHierarchy<IWindowClosedHandler>(
			GameObject::GetRoot(),
			[&](std::shared_ptr<IWindowClosedHandler> comp)
			{
				comp->OnWindowClosed();
			}
		);
	}
	static void CallResized(Vector2 prevSize, Vector2 newSize) {
		EventController::ExecuteHierarchy<IWindowResizedHandler>(
			GameObject::GetRoot(),
			[&](std::shared_ptr<IWindowResizedHandler> comp)
			{
				comp->OnWindowResized(prevSize, newSize);
			}
		);
	}
	static void CallLostFocus(sf::Event e) {
		EventController::ExecuteHierarchy<IWindowLostFocusHandler>(
			GameObject::GetRoot(),
			[&](std::shared_ptr<IWindowLostFocusHandler> comp)
			{
				comp->OnWindowLostFocus();
			}
		);
	}
	static void CallGainedFocus(sf::Event e) {
		EventController::ExecuteHierarchy<IWindowGainedFocusHandler>(
			GameObject::GetRoot(),
			[&](std::shared_ptr<IWindowGainedFocusHandler> comp)
			{
				comp->OnWindowGainedFocus();
			}
		);
	}

};