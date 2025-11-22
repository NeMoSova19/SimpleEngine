#include <stack>
#include <Engine/Events/Event.hpp>
#include <Engine/Debug/Logger.hpp>
#include <Engine/Core/Component.hpp>
#include <Engine/Core/CameraBase.hpp>
#include <Engine/Components/UI/Mask.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <Engine/Events/EventController.hpp>
#include <Engine/Core/ITransform.hpp>
#include <Windows.h>


Vector2 MouseModule::GetMouseWindowPos()
{
	return mouseData.windowPosition;
}

Vector2 MouseModule::GetMouseGlobalPos()
{
	POINT p{ (int)mouseData.windowPosition.x, (int)mouseData.windowPosition.y };
	ScreenToClient((HWND)hwnd, &p);
	return {(float)p.x, (float)p.y};
}

void MouseModule::SetMouseWindowPos(Vector2i pos)
{
	POINT p{ pos.x, pos.y };
	ClientToScreen((HWND)hwnd, &p);
	SetCursorPos(p.x, p.y);
}

void MouseModule::SetMouseGlobalPos(Vector2i pos)
{
	SetCursorPos(pos.x, pos.y);
}

//Vector2 MouseModule::GetMappedWindowPos()
//{
//	return mouseData.mappedPosition;
//}

void MouseModule::CallMouseWheelScrolled(Event::MouseWheelEvent e)
{
	mouseData.wheel = e.delta;

	if (isLocked) return;
	//if (!isLocked.empty()) return;

	onMouseWheel(mouseData);

	for (auto& user : foundUsers) {
		if (user.expired()) continue;

		EventController::Execute<IMouseWheelObjectHandler>(
			user.lock(),
			[](std::shared_ptr<IMouseWheelObjectHandler> e)
			{
				e->OnMouseWheelObject(mouseData);
			}
		);
	}
}

bool RContains(Rect const& r, Vector2 const& p) {
	return p.x >= r.left && p.x <= r.right && p.y >= r.top && p.y <= r.bottom;
}

void MouseModule::SetNewPosition(Vector2 newPos)
{
	newPosition = newPos;
	wasEdited = true;
}

void MouseModule::RefindUsers()
{
	//std::shared_ptr<Camera> cam = CameraBase::GetActiveCameraContainingPoint(mouseData.windowPosition);
	std::shared_ptr<CameraBase> cam = CameraBase::GetActiveCamera();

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

	auto oldFoundUsers = foundUsers;
	std::set<GameObject*> oldFoundUsersSet;
	for (auto& u : oldFoundUsers) {
		if (u.expired()) continue;
		oldFoundUsersSet.insert(u.lock().get());
	}

	foundUsers.clear();

	std::stack<Rect> maskStack;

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

			if (e->transform->Contains(mouseData.mappedPosition) && (!maskStack.empty() && RContains(maskStack.top(), mouseData.mappedPosition) || maskStack.empty()))
			{
				if (e->GetActive()) {
					foundUsers.emplace_front(e);
				}
			}

		},
		[&](std::shared_ptr<GameObject> e) {
			if (e->HasComponent<Mask>()) {
				maskStack.pop();
			}
		}
	);

	std::set<GameObject*> newFoundUsersSet;
	for (auto& u : foundUsers) {
		if (u.expired()) continue;
		newFoundUsersSet.insert(u.lock().get());
	}

	for (auto& u : oldFoundUsers) {
		if (u.expired()) continue;
		if (newFoundUsersSet.contains(u.lock().get())) continue;

		EventController::Execute<IMouseLeaveObjectHandler>(
			u.lock(),
			[](std::shared_ptr<IMouseLeaveObjectHandler> e) {
				e->OnMouseLeaveObject(mouseData);
			}
		);
	}

	for (auto& u : foundUsers) {
		if (u.expired()) continue;
		if (oldFoundUsersSet.contains(u.lock().get())) continue;

		EventController::Execute<IMouseEnterObjectHandler>(
			u.lock(),
			[](std::shared_ptr<IMouseEnterObjectHandler> e) {
				e->OnMouseEnterObject(mouseData);
			}
		);
	}
}

bool MouseModule::NotInUsers(std::shared_ptr<GameObject> go) {
	for (auto& u : foundUsers) {
		if (!u.expired() && u.lock() == go) {
			return false;
		}
	}
	return true;
}

void MouseModule::CallMouseButtonPressed(Event::MouseButtonEvent e)
{
	mouseData.keys[(size_t)e.button] = MouseData::ButtonState::Press;

	if (isLocked) return;
	//if (!isLocked.empty()) return;

	onMousePress(mouseData);
	
	for (auto& user : foundUsers) {
		if (user.expired()) continue;
		EventController::Execute<IMousePressObjectHandler>(
			user.lock(),
			[](std::shared_ptr<IMousePressObjectHandler> e) {
				e->OnMousePressObject(mouseData);
			}
		);
	}

	//EventController::CallAllGameObjects(
	//	[](std::shared_ptr<GameObject> go) {
	//		if (NotInUsers(go))
	//		{
	//			EventController::Execute<IMousePressOutObjectHandler>(
	//				go,
	//				[](std::shared_ptr<IMousePressOutObjectHandler> e) {
	//					e->OnMousePressOutObject(mouseData);
	//				}
	//			);
	//		}
	//	}
	//);
	//
	//selected_user = now_user;
	//
	//if (!now_user.expired()) {
	//	EventController::Execute<IMousePressObjectHandler>(
	//		now_user.lock(),
	//		[](std::shared_ptr<IMousePressObjectHandler> e) {
	//			e->OnMousePressObject(mouseData);
	//		}
	//	);
	//}

}

void MouseModule::CallMouseButtonReleased(Event::MouseButtonEvent e)
{
	mouseData.keys[(size_t)e.button] = MouseData::ButtonState::Release;

	if (isLocked) return;
	//if (!isLocked.empty()) return;

	onMouseRelease(mouseData);

	for (auto& user : foundUsers) {
		if (user.expired()) continue;
		EventController::Execute<IMouseReleaseObjectHandler>(
			user.lock(),
			[](std::shared_ptr<IMouseReleaseObjectHandler> e) {
				e->OnMouseReleaseObject(mouseData);
			}
		);
	}
}

void MouseModule::CallMouseMoved(Event::MouseMoveEvent e)
{
	mouseData.delta = Vector2(e.x, e.y) - mouseData.windowPosition;
	mouseData.windowPosition = { (float)e.x, (float)e.y };

	if (isLocked) return;
	//if (!isLocked.empty()) return;

	//Logger::LogErr("MouseMove");
	onMouseMove(mouseData);

	RefindUsers();
}

void MouseModule::CallMouseEntered(intptr_t hWnd)
{
	outWindow = false;
	hwnd = hWnd;

	if (isLocked) return;
	//if (!isLocked.empty()) return;

	onMouseEnterWindow(mouseData);
}

void MouseModule::CallMouseLeft()
{
	outWindow = true;

	if (isLocked) return;
	//if (!isLocked.empty()) return;

	onMouseLeftWindow(mouseData);
}

void MouseModule::UpdateLogic()
{
	if (ITransform::PopTransformUpdate()) {
		RefindUsers();
	}
	if (wasEdited) {
		wasEdited = false;
		Event e{ Event::Type::MouseMove };
		e.mouseMove.x = newPosition.x;
		e.mouseMove.y = newPosition.y;
		CallMouseMoved(e.mouseMove);
	}
	//if (outWindow) {
	//	Vector2 mPos = Mouse::GetPosition();
	//	Vector2 wPos = Windower::GetPosition();
	//	Vector2 dPos = mPos - wPos;
	//
	//	if (dPos != mouseData.windowPosition) {
	//		mouseData.windowPosition = dPos; 
	//
	//		UpdateMove();
	//	}
	//}
	mouseData.delta = 0;
}

void MouseModule::Init()
{
	//Vector2 mPos = Vector2::invalid;
	//Vector2 wPos = Windower::GetPosition();
	//Vector2 wSize = Windower::GetSize();

	//mPos -= wPos;
	//mouseData.windowPosition = mPos;
	//
	//if (mPos.x >= 0 && mPos.y >= 0 && mPos.x <= wSize.x && mPos.y <= wSize.y) {
	//	outWindow = false;
	//	return;
	//}
	//outWindow = true;
}

void MouseModule::Lock()
{
	//isLocked.push(true);
	isLocked = true;
}

void MouseModule::Unlock()
{
	//if(!isLocked.empty()) isLocked.pop();
	isLocked = false;
}

std::list<std::weak_ptr<GameObject>> MouseModule::CastPointer()
{
	return foundUsers;

	//cam = Camera::GetActiveCameraContainingPoint(mouseData.windowPosition);
	//
	//if (!cam) return {};
	//
	//Vector2 mappedPosition = cam->ScreenToWorld(mouseData.windowPosition);
	//
	//std::vector<std::shared_ptr<GameObject>> objects;
	//
	//EventController::CallAllGameObjects(
	//	[&](std::shared_ptr<GameObject> e) {
	//
	//		if (e->transform->Contains(mouseData.mappedPosition))
	//		{
	//			if (e->GetActive()) {
	//				objects.emplace_back(e);
	//			}
	//		}
	//	}
	//);
	//
	//return objects;
}
