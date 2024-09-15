//#include <Engine/Events/IEventOnEditable.hpp>
//#include <Engine/Components/UI/Mask.hpp>
//#include "stack"
//
//
//
//
////bool IEvent::ComponentIsActive(IEvent* e)
////{
////	return dynamic_cast<Component*>(e)->GetActive();
////}
////
////bool IEvent::ComponentIsActive(void* e)
////{
////	return ((Component*)e)->GetActive();
////}
////
////bool IEvent::IsDLC(void* e)
////{
////	//return GetClassDataf(((std::shared_ptr<Component>)e)->GetHash()).isDLC;
////	return false;
////}
////
////std::string IEvent::GetComponentName(std::shared_ptr<Component> e)
////{
////	return std::dynamic_pointer_cast<BasicClass>(e)->GetName();
////}
////
////bool IEvent::GameObjectIsActive(IEvent* e)
////{
////	return dynamic_cast<Component*>(e)->gameObject->GetActive();
////}
////
////IEvent* IEvent::Convert(std::shared_ptr<Component> e)
////{
////	return dynamic_cast<IEvent*>(e.get());
////}
////
////GameObject* IEvent::GetGameObject(IEvent* e)
////{
////	return dynamic_cast<Component*>(e)->gameObject;
////}
//
//bool RContains(sf::FloatRect r, Vector2 p) {
//	Vector2 v = p - Vector2(r.left, r.top);
//	return v <= Vector2(r.width, r.height) && v >= Vector2(0, 0);
//}
//std::string Wide2String2(std::wstring const& ws) {
//	return std::string(ws.begin(), ws.end());
//}
//
//void IEventMouse::CallOnMouseMove()
//{
//	GameObject* firstend_user{ nullptr };
//	std::stack<sf::FloatRect> mask_stack;
//	users.clear();
//
//	Call<IEventMouse>(
//		GameObject::GetRoot(),
//		true,
//		[&](IEventMouse* e) { // выполняется вторым
//			if (dynamic_cast<Component*>(e)->GetActive()) {
//				e->OnMouseMove();
//			}
//
//			if (dynamic_cast<Component*>(e)->gameObject->transform->Contains(SuperMouse::MappedPos()) && (!mask_stack.empty() && RContains(mask_stack.top(), SuperMouse::MappedPos()) || mask_stack.empty()))
//			{
//				if (dynamic_cast<Component*>(e)->gameObject->GetActive()) {
//					firstend_user = dynamic_cast<Component*>(e)->gameObject;
//					users.push_back(firstend_user);
//				}
//			}
//		},
//		[&](GameObject* e) { // выполняется первым
//			if (e->HasComponent<Mask>()) {
//				if (mask_stack.empty()) {
//					mask_stack.push(e->GetComponent<Mask>()->GetRect());
//				}
//				else {
//					mask_stack.push(Mask::Combine(mask_stack.top(), e->GetComponent<Mask>()->GetRect()));
//				}
//			}
//		},
//		[&](GameObject* e) {
//			if (e->HasComponent<Mask>()) {
//				mask_stack.pop();
//			}
//		}
//	);
//
//
//	//if (now_user != firstend_user->GetId()) {
//	//	if (AnyPointer::FindById(now_user)) {
//	//		Call<IEventMouse>(dynamic_cast<GameObject*>(AnyPointer::FindById(now_user)), false, [](IEventMouse* e) {e->OnMouseLeaveObject(); });
//	//	}
//	//	now_user = firstend_user->GetId();
//	//	if (AnyPointer::FindById(now_user)) {
//	//		Call<IEventMouse>(dynamic_cast<GameObject*>(AnyPointer::FindById(now_user)), false, [](IEventMouse* e) {e->OnMouseEnterObject(); });
//	//	}
//	//}
//	//
//	//Vector2 pos = SuperMouse::MappedPos();
//	//
//	//if (AnyPointer::FindById(selected_user)) {
//	//	if (SuperMouse::skip_move) {
//	//		grabData.delta_frame = { 0,0 };
//	//		SuperMouse::skip_move = false;
//	//	}
//	//	else {
//	//		grabData.delta_frame = pos - grabData.now_pos;
//	//	}
//	//	grabData.now_pos = pos;
//	//
//	//	Call<IEventMouse>(
//	//		dynamic_cast<GameObject*>(AnyPointer::FindById(selected_user)),
//	//		false,
//	//		[](IEventMouse* comp)
//	//		{
//	//		comp->OnMouseGrabObject(grabData);
//	//		}
//	//		);
//	//}
//	//else {
//	//	grabData.start_pos = grabData.now_pos = pos; grabData.delta_frame = {0,0};
//	//}
//}
//void IEventMouse::CallOnMouseWheel(Vector2 __arg1__) { // Mwheel, MwheelObject
//	//GameObject::NeedDraw = true;
//	Call<IEventMouse>(GameObject::GetRoot(), true, [&](IEventMouse* e)
//		{
//			if (ComponentIsActive(e)) {
//				e->OnMouseWheel(__arg1__);
//			}
//		}
//	);
//
//	if (now_user) {
//		size_t k = users.size();
//
//		for (auto i : users) {
//			k--;
//			Call<IEventMouse>(i, false, [&](IEventMouse* e) {e->OnMouseWheelObject(__arg1__, k); });
//		}
//	}
//}
//bool IEventMouse::NotInUsers(GameObject* go) {
//	for (auto& u : users) {
//		if (u == go) {
//			return false;
//		}
//	}
//	return true;
//}
//void IEventMouse::CallOnMousePress(MouseButton __arg1__) { // Mpress, MpressObject
//	//GameObject::NeedDraw = true;
//	Call<IEventMouse>(GameObject::GetRoot(), true, [&](IEventMouse* e)
//		{
//			if (ComponentIsActive(e))
//			{
//				e->OnMousePress(__arg1__);
//				if (NotInUsers(GetGameObject(e)))
//				{
//					e->OnMousePressOutObject(__arg1__);
//				}
//			}
//		}
//	);
//
//	selected_user = now_user;
//	//if (AnyPointer::FindById(now_user)) {
//	//	Call<IEventMouse>(dynamic_cast<GameObject*>(AnyPointer::FindById(now_user)), false, [&](IEventMouse* e) {e->OnMousePressObject(__arg1__); });
//	//}
//}
//void IEventMouse::CallOnMouseRelease(MouseButton __arg1__) { // Mrelease, MreleaseObject
//	//GameObject::NeedDraw = true;
//	Call<IEventMouse>(GameObject::GetRoot(), true, [&](IEventMouse* e)
//		{
//			if (ComponentIsActive(e)) {
//				e->OnMouseRelease(__arg1__);
//			}
//		}
//	);
//
//	selected_user = 0;
//	//if (AnyPointer::FindById(now_user)) {
//	//	Call<IEventMouse>(dynamic_cast<GameObject*>(AnyPointer::FindById(now_user)), false, [&](IEventMouse* e) {e->OnMouseReleaseObject(__arg1__); });
//	//}
//}
//
//void IEventStandart::CallUpdate()
//{
//	Call<IEventStandart>(
//		GameObject::GetRoot(),
//		true,
//		[&](IEventStandart* e) {},
//		[&](GameObject* e)
//		{
//			for (auto& u : e->GetComponents()) {
//				if (u->GetActive())
//					u->Update();
//			}
//		},
//		[&](GameObject* e)
//		{
//			for (auto& u : e->GetComponents()) {
//				if (u->GetActive())
//					u->RUpdate();
//			}
//		}
//	);
//}
