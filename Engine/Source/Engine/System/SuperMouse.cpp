#include <Engine/System/SuperMouse.hpp>
#include <Engine/Window/Windower.hpp>
#include <Engine/Events/IEventMouse.hpp>
#include <SFML/Window/Event.hpp>

void SuperMouse::Init()
{
	win_pos = Windower::GetMousePosition();
	map_pos = Windower::WinPosToCoords(win_pos);

	//Windower::AddEventCallback(sf::Event::EventType::MouseButtonPressed, [&](sf::Event e) {
	//	IEventMouse::CallOnMousePress(MouseButton(e.mouseButton.button));
	//	});
	//Windower::AddEventCallback(sf::Event::EventType::MouseButtonReleased, [&](sf::Event e) {
	//	IEventMouse::CallOnMouseRelease(MouseButton(e.mouseButton.button));
	//	});
	//Windower::AddEventCallback(sf::Event::EventType::MouseMoved, [&](sf::Event e) {
	//	win_pos  = { (float)e.mouseMove.x, (float)e.mouseMove.y };
	//	map_pos = Windower::WinPosToCoords(win_pos);
	//	desk_pos = Windower::WinPosToGlobal(win_pos);
	//	IEventMouse::CallOnMouseMove();
	//	});
	//Windower::AddEventCallback(sf::Event::EventType::MouseWheelScrolled, [&](sf::Event e) {
	//	IEventMouse::CallOnMouseWheel({ e.mouseWheelScroll.delta * int(e.mouseWheelScroll.wheel == sf::Mouse::Wheel::HorizontalWheel),
	//		e.mouseWheelScroll.delta * int(e.mouseWheelScroll.wheel == sf::Mouse::Wheel::VerticalWheel) });
	//	});
	//Windower::AddEventCallback(sf::Event::EventType::MouseLeft, [&](sf::Event e) {
	//	win_pos = Windower::GetMousePosition();
	//	map_pos = Windower::WinPosToCoords(win_pos);
	//	desk_pos = Windower::WinPosToGlobal(win_pos);
	//	IEventMouse::CallOnMouseMove();
	//	IEventMouse::CallOnMouseLeaveWindow();
	//	});
	//Windower::AddEventCallback(sf::Event::EventType::MouseEntered, [&](sf::Event e) {
	//	IEventMouse::CallOnMouseEnterWindow();
	//	});
}

void SuperMouse::SetPos(Vector2 pos)
{
	skip_move = true;
	sf::Mouse::setPosition(pos);
}

Vector2 SuperMouse::DesktopPos()
{
	return desk_pos;
}

Vector2 SuperMouse::WindowPos()
{
	return win_pos;
}

Vector2 SuperMouse::MappedPos()
{
	return map_pos;
}