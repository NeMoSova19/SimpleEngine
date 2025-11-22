#pragma once
#include <Engine/Events/Events.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Core/Component.hpp>
#include <Engine/Debug/Logger.hpp>
#include <Engine/Scene/SceneManager.hpp>

template<typename T>
concept IsIBaseEventData = std::is_base_of_v<IBaseEventData, T>;
template<typename T>
concept IsIBaseEventHandler = std::is_base_of_v<IBaseEventHandler, T>;
//template<typename T>
//concept IsIUserEventHandler = std::is_base_of_v<IUserEventHandler, T>;

struct StringEventRegister;

template<IsIBaseEventHandler T>
struct TypeEventRegister;

struct ENGINE_API EventController {
	friend struct StringEventRegister;

	template<IsIBaseEventHandler T>
	friend struct TypeEventRegister;

	template<IsIBaseEventHandler T>
	static void Execute(std::shared_ptr<GameObject> target, std::function<void(std::shared_ptr<T>)> func) {
		for (auto& [hash, component] : target->GetComponentsRef()) {
			auto handler = std::dynamic_pointer_cast<T>(component);
			if (!handler) continue;
			func(handler);
		}
	}

	template<IsIBaseEventHandler T>
	static void ExecuteHierarchy(std::shared_ptr<GameObject> root, std::function<void(std::shared_ptr<T>)> func) {
		Execute<T>(root, func);

		for (auto& child : root->GetChildren()) {
			ExecuteHierarchy(child, func);
		}
	}

	template<IsIBaseEventHandler T>
	static void ExecuteAllHierarchy(std::function<void(std::shared_ptr<T>)> func) 
	{
		for (auto& u : SceneManager::GetScenes()) {
			ExecuteHierarchy(u->GetRoot(), func);
		}
	}

	static void RaiseEvent(std::string eventName, std::shared_ptr<IBaseEventData> eventData = nullptr) {
		for (auto& [hash, u] : sub[eventName]) {
			u(eventData);
		}
	}

	template<IsIBaseEventHandler T, class D>
	static void RaiseEvent(std::shared_ptr<D> eventData = nullptr) {
		auto hash = typeid(T).hash_code();
		for (auto& [_, u] : sub2[hash]) {
			u(eventData);
		}
	}

	template<class T>
	static void Call(std::shared_ptr<GameObject> go, bool andChilds, std::function<void(std::shared_ptr<GameObject>)> userFuncBefore, std::function<void(std::shared_ptr<GameObject>)> userFuncAfter, std::function<void(std::shared_ptr<T>)> userFuncComponent) {
		if (!go->GetActive()) return;
		userFuncBefore(go);

		for (auto& [hash, component] : go->GetComponentsRef()) {
			if (!component->GetActive()) continue;

			auto componentT = std::dynamic_pointer_cast<T>(component);

			if (componentT) {
				userFuncComponent(componentT);
			}
		}

		if (andChilds)
			for (auto& i : go->GetChildren()) {
				Call<T>(i, andChilds, userFuncBefore, userFuncAfter, userFuncComponent);
			}

		userFuncAfter(go);
	}

	template<class T>
	static void CallComponents(std::shared_ptr<GameObject> go, bool andChilds, std::function<void(std::shared_ptr<T>)> userFuncComponent) {
		if (!go->GetActive()) return;

		for (auto& [hash, component] : go->GetComponentsRef()) {
			if (!component->GetActive()) continue;

			auto componentT = std::dynamic_pointer_cast<T>(component);

			if (componentT) {
				userFuncComponent(componentT);
			}
		}

		if (andChilds)
			for (auto& i : go->GetChildren()) {
				CallComponents<T>(i, andChilds, userFuncComponent);
			}
	}

	template<class T>
	static void CallAllComponents(std::function<void(std::shared_ptr<T>)> userFuncComponent) 
	{
		for (auto& u : SceneManager::GetScenes()) {
			CallComponents<T>(u->GetRoot(), true, userFuncComponent);
		}
	}

	template<class T>
	static void CallComponentsAndGO(std::shared_ptr<GameObject> go, bool andChilds, std::function<void(std::shared_ptr<GameObject>, std::shared_ptr<T>)> userFuncComponent) {
		if (!go->GetActive()) return;

		for (auto& [hash, component] : go->GetComponentsRef()) {
			if (!component->GetActive()) continue;

			auto componentT = std::dynamic_pointer_cast<T>(component);

			if (componentT) {
				userFuncComponent(go, componentT);
			}
		}

		if (andChilds)
			for (auto& i : go->GetChildren()) {
				CallComponentsAndGO<T>(i, andChilds, userFuncComponent);
			}
	}

	template<class T>
	static void CallAllComponentsAndGO(std::function<void(std::shared_ptr<GameObject>, std::shared_ptr<T>)> userFuncComponent)
	{
		for (auto& u : SceneManager::GetScenes()) {
			CallComponentsAndGO<T>(u->GetRoot(), true, userFuncComponent);
		}
	}

	//template<class T>
	//static void CallComponentsPairEx(std::function<void(std::shared_ptr<T>, std::shared_ptr<T>)> userFuncComponent, std::shared_ptr<GameObject> go1, std::shared_ptr<GameObject> go2)
	//{
	//	if (go1 == go2) return;
	//
	//	std::shared_ptr<T> comp1, comp2;
	//
	//	for (auto& [hash, component] : go1->GetComponentsRef()) {
	//		if (!component->GetActive()) continue;
	//
	//		auto componentT = std::dynamic_pointer_cast<T>(component);
	//
	//		if (componentT) {
	//			comp1 = componentT;
	//			break;
	//		}
	//	}
	//
	//	for (auto& [hash, component] : go2->GetComponentsRef()) {
	//		if (!component->GetActive()) continue;
	//
	//		auto componentT = std::dynamic_pointer_cast<T>(component);
	//
	//		if (componentT) {
	//			comp2 = componentT;
	//			break;
	//		}
	//	}
	//
	//	if (comp1 && comp2) {
	//		userFuncComponent(comp1, comp2);
	//	}
	//}
	//
	//
	//template<class T>
	//static size_t CallComponentsPair2(std::function<void(std::shared_ptr<T>, std::shared_ptr<T>)> userFuncComponent, std::shared_ptr<GameObject> go1, size_t minPos, std::shared_ptr<GameObject> go2 = GameObject::GetRoot(), size_t nowPos = 0) {
	//	if (!go2->GetActive()) return nowPos + go2->GetChildrenCount() + 1;
	//
	//	if (nowPos > minPos) {
	//		CallComponentsPairEx<T>(userFuncComponent, go1, go2);
	//	}
	//
	//	for (auto& i : go2->GetChildren()) {
	//		if (nowPos + i->GetChildrenCount() + 1 > minPos) {
	//			nowPos = CallComponentsPair2<T>(userFuncComponent, go1, minPos, i, nowPos + 1);
	//			continue;
	//		}
	//
	//		nowPos += i->GetChildrenCount() + 1;
	//	}
	//
	//	return nowPos;
	//}
	//
	//template<class T>
	//static size_t CallComponentsPair(std::function<void(std::shared_ptr<T>, std::shared_ptr<T>)> userFuncComponent, std::shared_ptr<GameObject> go = GameObject::GetRoot(), size_t pos = 0) {
	//	if (!go->GetActive()) return pos + 1;
	//
	//	CallComponentsPair2<T>(userFuncComponent, go, pos);
	//
	//	for (auto& i : go->GetChildren()) {
	//		pos = CallComponentsPair<T>(userFuncComponent, i, pos + 1);
	//	}
	//
	//	return pos;
	//}

	template<class T>
	static std::shared_ptr<T> TryFindComponent(GameObject* ptr) {
		for (auto& u : ptr->GetComponentsRef()) {
			std::shared_ptr<T> sptr = std::dynamic_pointer_cast<T>(u.second);
			if (sptr) return sptr;
		}
		return nullptr;
	}

	template<class T>
	static std::pair<size_t, std::shared_ptr<T>> TryFindComponentEx(GameObject* ptr) {
		for (auto& u : ptr->GetComponentsRef()) {
			std::shared_ptr<T> sptr = std::dynamic_pointer_cast<T>(u.second);
			if (sptr) return { u.first, sptr };
		}
		return { 0, nullptr };
	}

	template<class T>
	static void CallComponentsPair(std::function<void(std::shared_ptr<T>, std::shared_ptr<T>)> userFuncComponent) {

		auto& inst = GameObject::GetAllInstances();
		std::unordered_map<std::string, GameObject*>::iterator it1, it2;

		for (it1 = inst.begin(); it1 != inst.end(); it1++) 
		{
			if (!it1->second->GetActive()) continue;
			std::shared_ptr<T> it1comp = TryFindComponent<T>(it1->second);
			if (!it1comp) continue;

			it2 = it1;
			it2++;
			for (; it2 != inst.end(); it2++) 
			{
				if (!it2->second->GetActive()) continue;
				std::shared_ptr<T> it2comp = TryFindComponent<T>(it2->second);
				if (!it2comp) continue;
				
				userFuncComponent(it1comp, it2comp);
			}
		}
	}

	template<class T>
	static void CallComponentsPairEx(std::function<void(size_t, std::shared_ptr<T>, size_t, std::shared_ptr<T>)> userFuncComponent) {

		auto& inst = GameObject::GetAllInstances();
		std::unordered_map<std::string, GameObject*>::iterator it1, it2;

		for (it1 = inst.begin(); it1 != inst.end(); it1++)
		{
			if (!it1->second->GetActive()) continue;
			auto [hash_a, it1comp] = TryFindComponentEx<T>(it1->second);
			if (!it1comp) continue;

			it2 = it1;
			it2++;
			for (; it2 != inst.end(); it2++)
			{
				if (!it2->second->GetActive()) continue;
				auto [hash_b, it2comp] = TryFindComponentEx<T>(it2->second);
				if (!it2comp) continue;

				userFuncComponent(hash_a, it1comp, hash_b, it2comp);
			}
		}
	}

	static void CallGameObjects(std::shared_ptr<GameObject> go, bool andChilds, std::function<void(std::shared_ptr<GameObject>)> userFuncBefore, std::function<void(std::shared_ptr<GameObject>)> userFuncAfter) {
		if (!go->GetActive()) return;
		userFuncBefore(go);

		if (andChilds)
			for (auto& i : go->GetChildren()) {
				CallGameObjects(i, andChilds, userFuncBefore, userFuncAfter);
			}

		userFuncAfter(go);
	}

	static void CallAllGameObjects(std::function<void(std::shared_ptr<GameObject>)> userFuncBefore, std::function<void(std::shared_ptr<GameObject>)> userFuncAfter)
	{
		for (auto& u : SceneManager::GetScenes()) {
			CallGameObjects(u->GetRoot(), true, userFuncBefore, userFuncAfter);
		}
	}

	static void CallGameObjects(std::shared_ptr<GameObject> go, bool andChilds, std::function<void(std::shared_ptr<GameObject>)> userFunc) {
		if (!go->GetActive()) return;
		userFunc(go);

		if (andChilds)
			for (auto& i : go->GetChildren()) {
				CallGameObjects(i, andChilds, userFunc);
			}
	}

	static void CallAllGameObjects(std::function<void(std::shared_ptr<GameObject>)> userFunc) 
	{
		for (auto& u : SceneManager::GetScenes()) {
			CallGameObjects(u->GetRoot(), true, userFunc);
		}
	}

	template<class T>
	static void CallReverce(std::shared_ptr<GameObject> go, bool andChilds, std::function<void(std::shared_ptr<GameObject>)> userFuncBefore, std::function<void(std::shared_ptr<GameObject>)> userFuncAfter, std::function<void(std::shared_ptr<T>)> userFuncComponent) {
		if (!go->GetActive()) return;
		userFuncBefore(go);

		if (andChilds)
			for (auto i : go->GetChildren()) {
				CallReverce<T>(i, andChilds, userFuncAfter, userFuncBefore, userFuncComponent);
			}

		for (auto& [hash, component] : go->GetComponentsRef()) {
			if (!component->GetActive()) continue;

			auto componentT = std::dynamic_pointer_cast<T>(component);

			if (componentT) {
				userFuncComponent(componentT);
			}
		}

		userFuncAfter(go);
	}

	template<class T>
	static void CallParent(std::shared_ptr<GameObject> go, std::function<void(std::shared_ptr<GameObject>)> userFuncBefore, std::function<void(std::shared_ptr<GameObject>)> userFuncAfter, std::function<void(std::shared_ptr<T>)> userFuncComponent) {
		if (!go->GetParent().expired()) {
			Call(go->GetParent(), false, userFuncAfter, userFuncBefore, userFuncComponent);
		}
	}

private:

	static size_t Subscribe(std::string eventName, std::function<void(std::shared_ptr<IBaseEventData>)> f)
	{
		auto& eventContainer = sub[eventName];

		if (eventContainer.empty()) {
			eventContainer[0] = f;
		}
		else {
			eventContainer[eventContainer.rbegin()->first + 1] = f;
		}

		return eventContainer.rbegin()->first;
	}

	template<IsIBaseEventHandler T>
	static size_t Subscribe(std::function<void(std::shared_ptr<IBaseEventData>)> f)
	{
		auto hash = typeid(T).hash_code();
		auto& eventContainer = sub2[hash];

		if (eventContainer.empty()) {
			eventContainer[0] = f;
		}
		else {
			eventContainer[eventContainer.rbegin()->first + 1] = f;
		}

		Logger::LogDbg("Subscribe [ " + std::to_string(hash) + " " + std::to_string(eventContainer.rbegin()->first) + " ]");
		return eventContainer.rbegin()->first;
	}

	static void Unsubscribe(std::string eventName, size_t hash) {
		if (hash == (size_t)(-1)) return;
		sub[eventName].erase(hash);
	}

	template<IsIBaseEventHandler T>
	static void Unsubscribe(size_t hash) {
		auto eventHash = typeid(T).hash_code();
		Logger::LogDbg("Unsubscribe [ " + std::to_string(eventHash) + " " + std::to_string(hash) + " ]");
		if (hash == (size_t)(-1)) return;
		sub2[eventHash].erase(hash);
	}

	static std::map<std::string, std::map<size_t, std::function<void(std::shared_ptr<IBaseEventData>)>>> sub;
	static std::map<size_t, std::map<size_t, std::function<void(std::shared_ptr<IBaseEventData>)>>> sub2;
};


struct ENGINE_API StringEventRegister {
	StringEventRegister(std::string eventName, auto func) : eventName(eventName) {
		hash = EventController::Subscribe(eventName, func);
	}

	~StringEventRegister() {
		EventController::Unsubscribe(eventName, hash);
	}
private:
	std::string eventName;
	size_t hash{ (size_t)-1 };
};

template<IsIBaseEventHandler T>
struct ENGINE_API TypeEventRegister {

	TypeEventRegister(auto func) {
		hash = EventController::Subscribe<T>(func);
	}

	template<IsMemberFunctionP FuncT, IsClassRef ClassT>
	TypeEventRegister(FuncT cm, ClassT& c) {
		auto binder = std::bind(cm, std::ref(c), std::placeholders::_1);
		hash = EventController::Subscribe<T>(std::function<void(std::shared_ptr<IBaseEventData>)>(binder));
	}

	template<IsMemberFunctionP FuncT, IsClassPointer ClassT>
	TypeEventRegister(FuncT cm, ClassT c) {
		auto binder = std::bind(cm, std::ref(*c), std::placeholders::_1);
		hash = EventController::Subscribe<T>(std::function<void(std::shared_ptr<IBaseEventData>)>(binder));
	}

	~TypeEventRegister() {
		EventController::Unsubscribe<T>(hash);
	}
private:
	size_t hash{ (size_t)-1 };
};