#include <Engine/Events/WindowModule.hpp>

void WindowModule::CallClosed(Event e) {
	onWindowClosed();
}
void WindowModule::CallResized(Vector2 prevSize, Vector2 newSize) {
	onWindowResized(prevSize, newSize);
}
void WindowModule::CallLostFocus(Event e) {
	onWindowLostFocus();
}
void WindowModule::CallGainedFocus(Event e) {
	onWindowGainedFocus();
}