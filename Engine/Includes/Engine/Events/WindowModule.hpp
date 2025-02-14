#pragma once
#include <Engine/Events/IEventWindow.hpp>

struct WindowModule 
{

	static void CallClosed(sf::Event e) {
		EventController::ExecuteAllHierarchy<IWindowClosedHandler>(
			[&](std::shared_ptr<IWindowClosedHandler> comp)
			{
				comp->OnWindowClosed();
			}
		);
	}
	static void CallResized(Vector2 prevSize, Vector2 newSize) {
		EventController::ExecuteAllHierarchy<IWindowResizedHandler>(
			[&](std::shared_ptr<IWindowResizedHandler> comp)
			{
				comp->OnWindowResized(prevSize, newSize);
			}
		);
	}
	static void CallLostFocus(sf::Event e) {
		EventController::ExecuteAllHierarchy<IWindowLostFocusHandler>(
			[&](std::shared_ptr<IWindowLostFocusHandler> comp)
			{
				comp->OnWindowLostFocus();
			}
		);
	}
	static void CallGainedFocus(sf::Event e) {
		EventController::ExecuteAllHierarchy<IWindowGainedFocusHandler>(
			[&](std::shared_ptr<IWindowGainedFocusHandler> comp)
			{
				comp->OnWindowGainedFocus();
			}
		);
	}

};