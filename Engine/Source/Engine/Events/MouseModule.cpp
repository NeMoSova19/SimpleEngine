#include <stack>
#include <SFML/Window/Event.hpp>
#include <Engine/System/Logger.hpp>
#include <Engine/System/Component.hpp>
#include <Engine/Components/Camera.hpp>
#include <Engine/Components/UI/Mask.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <Engine/Events/EventController.hpp>
#include <Engine/Components/2D/Transform.hpp>

void MouseModule::CallMouseWheelScrolled(sf::Event::MouseWheelScrollEvent e)
{
	mouseData.windowPosition = { (float)e.x, (float)e.y };

	bool x = e.wheel == sf::Mouse::Wheel::HorizontalWheel;
	mouseData.wheel = { x * e.delta, !x * e.delta };

	EventController::CallGameObjects(
		GameObject::GetRoot(),
		true,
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

	EventController::ExecuteHierarchy<IMouseWheelHandler>(
		GameObject::GetRoot(),
		[](std::shared_ptr<IMouseWheelHandler> handler)
		{
			handler->OnMouseWheel(mouseData);
		}
	);
}

bool RContains(sf::FloatRect r, Vector2 p) {
	Vector2 v = p - Vector2(r.left, r.top);
	return v <= Vector2(r.width, r.height) && v >= Vector2(0, 0);
}

void MouseModule::UpdateMove()
{
	
	// если просто курсор вышел за границу камер, то его mappedPos должен быть невалидным
	// если курсор при перетаскивании вышел за границу камер, то его mappedPos должен продолжать обновляться относительно камеры в которой произошел захват (просто последняя камера)
	// во всех случаях windowPos должен быть обновлен
	// ScreenPos не нашел применение на данный момент, он должен быть закомментирован
	// Добавить события перетаскивания и удержания

	auto _cam = Camera::GetActiveCameraContainingPoint(mouseData.windowPosition);
	cam = _cam;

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
	//Logger::LogInfoF("WPos: [x: {}, y: {}]", mouseData.windowPosition.x, mouseData.windowPosition.y);
	//Logger::LogInfoF("MPos: [x: {}, y: {}]", mouseData.mappedPosition.x, mouseData.mappedPosition.y);

	std::weak_ptr<GameObject> firstEndUser;
	std::stack<sf::FloatRect> maskStack;
	users.clear();

	EventController::CallGameObjects(
		GameObject::GetRoot(),
		true,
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

	//Vector2 pos = mouseData.mappedPosition;
	//
	//if (AnyPointer::FindById(selected_user)) {
	//	if (SuperMouse::skip_move) {
	//		grabData.delta_frame = { 0,0 };
	//		SuperMouse::skip_move = false;
	//	}
	//	else {
	//		grabData.delta_frame = pos - grabData.now_pos;
	//	}
	//	grabData.now_pos = pos;
	//
	//	Call<IEventMouse>(
	//		dynamic_cast<std::shared_ptr<GameObject>>(AnyPointer::FindById(selected_user)),
	//		false,
	//		[](IEventMouse* comp)
	//		{
	//		comp->OnMouseGrabObject(grabData);
	//		}
	//		);
	//}
	//else {
	//	grabData.start_pos = grabData.now_pos = pos; grabData.delta_frame = {0,0};
	//}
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
	mouseData.mappedPosition = cam->ScreenToWorld(mouseData.windowPosition);

	EventController::CallGameObjects(
		GameObject::GetRoot(),
		true,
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
	mouseData.mappedPosition = cam->ScreenToWorld(mouseData.windowPosition);

	EventController::CallGameObjects(
		GameObject::GetRoot(),
		true,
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

//std::string Wide2String2(std::wstring const& ws) {
//	return std::string(ws.begin(), ws.end());
//}

void MouseModule::CallMouseMoved(sf::Event::MouseMoveEvent e)
{
	isUpdated = true;
	mouseData.windowPosition = { (float)e.x, (float)e.y };

	UpdateMove();
}

void MouseModule::CallMouseEntered()
{
	outWindow = false;
	EventController::ExecuteHierarchy<IMouseEnterWindowHandler>(
		GameObject::GetRoot(),
		[](std::shared_ptr<IMouseEnterWindowHandler> handler)
		{
			handler->OnMouseEnterWindow();
		}
	);
}

void MouseModule::CallMouseLeft()
{
	outWindow = true;
	EventController::ExecuteHierarchy<IMouseLeaveWindowHandler>(
		GameObject::GetRoot(),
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
	
		//
		//if (!dPos.is_zero()) {
		//	mouseData.windowPosition += dPos;
		//	mouseData.mappedPosition += dPos;
		//	mouseData.delta = dPos;
		//
		//	// вызов move
		//}
	
	}
	for (auto& [key, val] : times) {
		// val += DeltaTime();
	}
	isUpdated = false;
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