#pragma once
#include <Engine/System/GameObject.hpp>
#include <functional>

struct Component;

struct EditorData {
	static inline std::shared_ptr<GameObject> selectedGO{ nullptr };
};

struct VISUALIZER_DLL IEvent {
	IEvent() = default;
	virtual ~IEvent() = default;

	template<class T>
	static void Call(std::shared_ptr<GameObject> go, bool andChilds, std::function<void(std::shared_ptr<GameObject>)> userFuncBefore, std::function<void(std::shared_ptr<GameObject>)> userFuncAfter, std::function<void(std::shared_ptr<T>)> userFuncComponent) {
		if (!go->GetActive()) return;
		userFuncBefore(go);

		for (auto& [hash, component] : go->GetComponentsRef()) {
			if (!ComponentIsActive(component)) continue;

			auto componentT = std::dynamic_pointer_cast<T>(ToIEvent(component));

			if (componentT) {
				userFuncComponent(componentT);
			}
		}

		if (andChilds)
			for (auto& i : go->GetChildrens()) {
				Call<T>(i, andChilds, userFuncBefore, userFuncAfter, userFuncComponent);
			}

		userFuncAfter(go);
	}

	template<class T>
	static void CallComponents(std::shared_ptr<GameObject> go, bool andChilds, std::function<void(std::shared_ptr<T>)> userFuncComponent) {
		if (!go->GetActive()) return;

		for (auto& [hash, component] : go->GetComponentsRef()) {
			if (!ComponentIsActive(component)) continue;

			auto componentT = std::dynamic_pointer_cast<T>(ToIEvent(component));

			if (componentT) {
				userFuncComponent(componentT);
			}
		}

		if (andChilds)
			for (auto& i : go->GetChildrens()) {
				CallComponents<T>(i, andChilds, userFuncComponent);
			}

	}

	template<class T>
	static void CallGameObjects(std::shared_ptr<GameObject> go, bool andChilds, std::function<void(std::shared_ptr<GameObject>)> userFuncBefore, std::function<void(std::shared_ptr<GameObject>)> userFuncAfter) {
		if (!go->GetActive()) return;
		userFuncBefore(go);

		if (andChilds)
			for (auto& i : go->GetChildrens()) {
				CallGameObjects<T>(i, andChilds, userFuncBefore, userFuncAfter);
			}

		userFuncAfter(go);
	}

	template<class T>
	static void CallReverce(std::shared_ptr<GameObject> go, bool andChilds, std::function<void(std::shared_ptr<GameObject>)> userFuncBefore, std::function<void(std::shared_ptr<GameObject>)> userFuncAfter, std::function<void(std::shared_ptr<T>)> userFuncComponent) {
		if (!go->GetActive()) return;
		userFuncBefore(go);

		if (andChilds)
			for (auto i : go->GetChildrens()) {
				CallReverce<T>(i, andChilds, userFuncAfter, userFuncBefore, userFuncComponent);
			}

		for (auto& [hash, component] : go->GetComponentsRef()) {
			if (!ComponentIsActive(component)) continue;

			auto componentT = std::dynamic_pointer_cast<T>(ToIEvent(component));

			if (componentT) {
				userFuncComponent(componentT);
			}
		}

		userFuncAfter(go);
	}

	template<class T>
	static void CallParent(std::shared_ptr<GameObject> go, std::function<void(std::shared_ptr<GameObject>)> userFuncBefore, std::function<void(std::shared_ptr<GameObject>)> userFuncAfter, std::function<void(std::shared_ptr<T>)> userFuncComponent) {
		if (go->GetParent()) {
			Call(go->GetParent(), false, userFuncAfter, userFuncBefore, userFuncComponent);
		}
	}

private:
	static bool ComponentIsActive(const std::shared_ptr<Component>);
	static std::shared_ptr<IEvent> ToIEvent(const std::shared_ptr<Component>);
};