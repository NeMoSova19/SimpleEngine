#include <stack>
#include <SFML/Window/Event.hpp>
#include <Engine/Debug/Logger.hpp>
#include <Engine/Core/Component.hpp>
#include <Engine/Components/Camera/Camera.hpp>
#include <Engine/Components/UI/Mask.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <Engine/Events/EventController.hpp>
#include <Engine/Components/2D/Transform.hpp>

Vector2 MouseModule::GetMouseWindowPos()
{
	return mouseData.windowPosition;
}

Vector2 MouseModule::GetMappedWindowPos()
{
	return mouseData.mappedPosition;
}

void MouseModule::CallMouseWheelScrolled(sf::Event::MouseWheelScrollEvent e)
{
	mouseData.windowPosition = { (float)e.x, (float)e.y };

	bool x = e.wheel == sf::Mouse::Wheel::HorizontalWheel;
	mouseData.wheel = { x * e.delta, !x * e.delta };

	EventController::CallAllGameObjects(
		[](std::shared_ptr<GameObject> go)
		{
			EventController::Execute<IMouseWheelHandler>(
				go,
				[](std::shared_ptr<IMouseWheelHandler> e)
				{
					e->OnMouseWheel(mouseData);
				}
			);
		}
	);

	if (!now_user.expired()) {
		size_t k = users.size();

		for (auto user : users) {
			k--;
			EventController::Execute<IMouseWheelObjectHandler>(
				user.lock(),
				[](std::shared_ptr<IMouseWheelObjectHandler> e)
				{
					e->OnMouseWheelObject(mouseData);
				}
			);
		}
	}

	EventController::ExecuteAllHierarchy<IMouseWheelHandler>(
		[](std::shared_ptr<IMouseWheelHandler> handler)
		{
			handler->OnMouseWheel(mouseData);
		}
	);
}

bool RContains(sf::FloatRect const& r, Vector2 const& p) {
	return p.x >= r.left && p.x <= r.left + r.width && p.y >= r.top && p.y <= r.top + r.height;
}

void MouseModule::UpdateMove()
{
	cam = Camera::GetActiveCameraContainingPoint(mouseData.windowPosition);

	if (cam) {
		if (outWindow) {
			mouseData.mappedPosition = Vector2::invalid;
		}
		else {
			mouseData.mappedPosition = cam->ScreenToWorld(mouseData.windowPosition);
		}
	}
	else {
		mouseData.mappedPosition = Vector2::invalid;
	}

	isUpdated = true;

	std::weak_ptr<GameObject> firstEndUser;
	std::stack<sf::FloatRect> maskStack;
	users.clear();

	EventController::CallAllGameObjects(
		[&](std::shared_ptr<GameObject> e) { // выполняется первым
			if (e->HasComponent<Mask>()) {
				if (maskStack.empty()) {
					maskStack.push(e->GetComponent<Mask>()->GetRect());
				}
				else {
					maskStack.push(Mask::Combine(maskStack.top(), e->GetComponent<Mask>()->GetRect()));
				}
			}

			EventController::Execute<IMouseMoveHandler>( // OnMouseMove
				e,
				[](std::shared_ptr<IMouseMoveHandler> handler)
				{
					handler->OnMouseMove(mouseData);
				}
			);

			if (e->transform->Contains(mouseData.mappedPosition) && (!maskStack.empty() && RContains(maskStack.top(), mouseData.mappedPosition) || maskStack.empty()))
			{
				if (e->GetActive()) {
					firstEndUser = e;
					users.emplace_back(firstEndUser);
				}
			}

		},
		[&](std::shared_ptr<GameObject> e) {
			if (e->HasComponent<Mask>()) {
				maskStack.pop();
			}
		}
	);


	if (now_user.expired() && !firstEndUser.expired() || now_user.lock() != firstEndUser.lock()) {
		if (!now_user.expired())
		{
			EventController::Execute<IMouseLeaveObjectHandler>( // OnMouseMove
				now_user.lock(),
				[](std::shared_ptr<IMouseLeaveObjectHandler> handler)
				{
					handler->OnMouseLeaveObject(mouseData);
				}
			);
		}
		now_user = firstEndUser;
		if (!now_user.expired())
		{
			EventController::Execute<IMouseEnterObjectHandler>( // OnMouseMove
				now_user.lock(),
				[](std::shared_ptr<IMouseEnterObjectHandler> handler)
				{
					handler->OnMouseEnterObject(mouseData);
				}
			);
		}
	}
}

bool MouseModule::NotInUsers(std::shared_ptr<GameObject> go) {
	for (auto& u : users) {
		if (!u.expired() && u.lock() == go) {
			return false;
		}
	}
	return true;
}

void MouseModule::CallMouseButtonPressed(sf::Event::MouseButtonEvent e)
{
	mouseData.keys[(size_t)e.button] = MouseData::ButtonState::Press;
	mouseData.windowPosition = { (float)e.x, (float)e.y };
	if (cam) {
		mouseData.mappedPosition = cam->ScreenToWorld(mouseData.windowPosition);
	}
	else {
		mouseData.mappedPosition = Vector2::invalid;
	}


	EventController::CallAllGameObjects(
		[](std::shared_ptr<GameObject> go) {
			EventController::Execute<IMousePressHandler>(
				go,
				[](std::shared_ptr<IMousePressHandler> e) {
					e->OnMousePress(mouseData);
				}
			);
			if (NotInUsers(go))
			{
				EventController::Execute<IMousePressOutObjectHandler>(
					go,
					[](std::shared_ptr<IMousePressOutObjectHandler> e) {
						e->OnMousePressOutObject(mouseData);
					}
				);
			}
		}
	);

	selected_user = now_user;

	if (!now_user.expired()) {
		EventController::Execute<IMousePressObjectHandler>(
			now_user.lock(),
			[](std::shared_ptr<IMousePressObjectHandler> e) {
				e->OnMousePressObject(mouseData);
			}
		);
	}

}

void MouseModule::CallMouseButtonReleased(sf::Event::MouseButtonEvent e)
{
	mouseData.keys[(size_t)e.button] = MouseData::ButtonState::Release;
	mouseData.windowPosition = { (float)e.x, (float)e.y };
	if (cam) {
		mouseData.mappedPosition = cam->ScreenToWorld(mouseData.windowPosition);
	}
	else {
		mouseData.mappedPosition = Vector2::invalid;
	}


	EventController::CallAllGameObjects(
		[](std::shared_ptr<GameObject> go) {
			EventController::Execute<IMouseReleaseHandler>(
				go,
				[](std::shared_ptr<IMouseReleaseHandler> e) {
					e->OnMouseRelease(mouseData);
				}
			);
		}
	);

	selected_user.reset();

	if (!now_user.expired()) {
		EventController::Execute<IMouseReleaseObjectHandler>(
			now_user.lock(),
			[](std::shared_ptr<IMouseReleaseObjectHandler> e) {
				e->OnMouseReleaseObject(mouseData);
			}
		);
	}
}

void MouseModule::CallMouseMoved(sf::Event::MouseMoveEvent e)
{
	mouseData.delta = Vector2(e.x, e.y) - mouseData.windowPosition;
	mouseData.windowPosition = { (float)e.x, (float)e.y };

	UpdateMove();
}

void MouseModule::CallMouseEntered()
{
	outWindow = false;
	EventController::ExecuteAllHierarchy<IMouseEnterWindowHandler>(
		[](std::shared_ptr<IMouseEnterWindowHandler> handler)
		{
			handler->OnMouseEnterWindow();
		}
	);
}

void MouseModule::CallMouseLeft()
{
	outWindow = true;
	EventController::ExecuteAllHierarchy<IMouseLeaveWindowHandler>(
		[](std::shared_ptr<IMouseLeaveWindowHandler> handler)
		{
			handler->OnMouseLeaveWindow();
		}
	);
}

void MouseModule::UpdateLogic()
{
	if (Transform::PopTransformUpdate() && !isUpdated) {
		UpdateMove();
	}
	if (outWindow) {
		Vector2 mPos = sf::Mouse::getPosition();
		Vector2 wPos = Windower::GetPosition();
		Vector2 dPos = mPos - wPos;
	
		if (dPos != mouseData.windowPosition) {
			mouseData.windowPosition = dPos; 
	
			UpdateMove();
		}
	}
	isUpdated = false;
	mouseData.delta = 0;
}

void MouseModule::Init()
{
	Vector2 mPos = sf::Mouse::getPosition();
	Vector2 wPos = Windower::GetPosition();
	Vector2 wSize = Windower::GetSize();

	mPos -= wPos;
	mouseData.windowPosition = mPos;

	if (mPos.x >= 0 && mPos.y >= 0 && mPos.x <= wSize.x && mPos.y <= wSize.y) {
		outWindow = false;
		return;
	}
	outWindow = true;
}

std::vector<std::shared_ptr<GameObject>> MouseModule::CastPointer()
{
	cam = Camera::GetActiveCameraContainingPoint(mouseData.windowPosition);

	if (!cam) return {};
	
	Vector2 mappedPosition = cam->ScreenToWorld(mouseData.windowPosition);

	std::vector<std::shared_ptr<GameObject>> objects;

	EventController::CallAllGameObjects(
		[&](std::shared_ptr<GameObject> e) {

			if (e->transform->Contains(mouseData.mappedPosition))
			{
				if (e->GetActive()) {
					objects.emplace_back(e);
				}
			}
		}
	);

	return objects;
}
