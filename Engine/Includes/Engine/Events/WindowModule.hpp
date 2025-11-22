#pragma once
#include <Engine/Events/IEventWindow.hpp>
#include <Engine/Events/Delegate.hpp>
#include <Engine/Events/Event.hpp>

struct ENGINE_API WindowModule
{
	static void CallClosed(Event e);
	static void CallResized(Vector2 prevSize, Vector2 newSize);
	static void CallLostFocus(Event e);
	static void CallGainedFocus(Event e);

	static inline Delegate<void()> onWindowClosed;
	static inline Delegate<void(Vector2, Vector2)> onWindowResized;
	static inline Delegate<void()> onWindowLostFocus;
	static inline Delegate<void()> onWindowGainedFocus;
};