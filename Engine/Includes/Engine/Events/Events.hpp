#pragma once
#include <Engine/System/GameObject.hpp>
#include <functional>

struct Component;

struct IEvent {
	IEvent() = default;
	virtual ~IEvent() = default;

	template<class T>
	static void Call(GameObject* go, bool andChilds, std::function<void(GameObject*)> userFuncBefore, std::function<void(GameObject*)> userFuncAfter, std::function<void(std::shared_ptr<T>)> userFuncComponent) {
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
	static void CallReverce(GameObject* go, bool andChilds) {

	}

	template<class T>
	static void CallParent(GameObject* go) {

	}

private:
	static bool ComponentIsActive(const std::shared_ptr<Component>);
	static std::shared_ptr<IEvent> ToIEvent(const std::shared_ptr<Component>);
};







//struct VISUALIZER_DLL IEvent2 {
//protected:
//
//	template<class T>
//	static void Call(GameObject* go, bool and_childs, std::function<void(T*)> comp, std::function<void(GameObject*)> go_pre = [](GameObject*) {}, std::function<void(GameObject*)> go_post = [](GameObject*) {}) {
//		if (!go->GetActive()) return;
//		go_pre(go);
//
//		for (auto& i : go->GetComponents()) {
//			if (!ComponentIsActive(i.get())) continue;
//			if (IsDLC(i.get())) {
//				continue;
//			}
//			T* ptr = dynamic_cast<T*>(Convert(i));
//			//if (ptr) std::cout << ptr->test << '\n';
//			
//			try {
//				if (ptr) {
//					//Logger::Message("Try " + w2s2(go->GetName()) + "\t" + GetComponentName(i) + "\t" + " Component, by \t" + typeid(T).name());
//					//std::wcout << "Try " << go->GetName() << " GameObject, "; std::cout << GetComponentName(i) << " Component, by " << typeid(T).name() << '\n';
//					comp(ptr);
//				}
//			}
//			catch (std::exception& e) {
//				//std::wcout << "Error in " << go->GetName() << " GameObject, in "; std::cout << GetComponentName(i) << " Component, by " << typeid(T).name() << ". Error: ";
//				Logger::LogErr(e.what());
//			}
//			catch (...) {
//				Logger::LogErr(L"Access violation");
//			}
//		}
//
//		if (and_childs)
//			for (auto i : go->GetChildrens()) {
//				Call<T>(i, and_childs, comp, go_pre, go_post);
//			}
//
//		go_post(go);
//	}
//
//	template<class T>
//	static void CallAll(GameObject* go, bool and_childs, std::function<void(T*)> comp, std::function<void(GameObject*)> go_pre = [](GameObject*) {}, std::function<void(GameObject*)> go_post = [](GameObject*) {}) {
//		if (!go->GetActive()) return;
//		go_pre(go);
//
//		for (auto i : go->GetComponents()) {
//			if (!ComponentIsActive(i.get())) continue;
//			T* ptr = dynamic_cast<T*>(Convert(i));
//
//			try {
//				if (ptr) {
//					comp(ptr);
//				}
//			}
//			catch (std::exception& e) {
//				Logger::LogErr(e.what());
//			}
//			catch (...) {
//				Logger::LogErr(L"Access violation");
//			}
//		}
//
//		if (and_childs)
//			for (auto i : go->GetChildrens()) {
//				CallAll<T>(i, and_childs, comp, go_pre, go_post);
//			}
//
//		go_post(go);
//	}
//
//
//	template<class T>
//	static void CallR(GameObject* go, bool and_childs, std::function<void(T*)> comp, std::function<void(GameObject*)> go_pre = [](GameObject*) {}, std::function<void(GameObject*)> go_post = [](GameObject*) {}) {
//		if (!go->GetActive()) return;
//		go_pre(go);
//
//		if (and_childs)
//			for (auto i : go->GetChildrens()) {
//				CallR<T>(i, and_childs, comp, go_pre, go_post);
//			}
//
//		for (auto i : go->GetComponents()) {
//			if (!ComponentIsActive(i.get())) continue;
//			T* ptr = dynamic_cast<T*>(Convert(i));
//
//			try {
//				if (ptr) {
//					comp(ptr);
//				}
//			}
//			catch (std::exception& e) {
//				Logger::LogErr(e.what());
//			}
//			//catch (...) {
//			//	Logger::LogErr(L"Access violation");
//			//}
//		}
//
//		
//
//		go_post(go);
//	}
//
//	template<class T>
//	static void CallParent(GameObject* go, std::function<void(T*)> comp, std::function<void(GameObject*)> go_pre = [](GameObject*) {}, std::function<void(GameObject*)> go_post = [](GameObject*) {}) {
//		if (!go->GetParent()) return;
//		if (!go->GetParent()->GetActive()) return;
//		Call(go->GetParent(), false, comp, go_pre, go_post);
//	}
//
//
//private:
//	static IEvent* Convert(std::shared_ptr<Component>);
//	static bool ComponentIsActive(void*);
//	static bool IsDLC(void*);
//	static std::string GetComponentName(std::shared_ptr<Component>);
//
//	static std::string w2s2(std::wstring ws) {
//		return std::string(ws.begin(), ws.end());
//	}
//
//protected:
//	static bool ComponentIsActive(IEvent*);
//	static bool GameObjectIsActive(IEvent*);
//	static GameObject* GetGameObject(IEvent*);
//
//};



#include <Engine/System/SuperMouse.hpp>
#include <Engine/System/Logger.hpp>
#include <SFML/Window/Event.hpp>
#include <Engine/Settings.hpp>
#include <typeinfo>
#include <vector>
#include <map>

struct EditorData {
	static inline GameObject* selectedGO{ nullptr };
};

class SuperMouse;
struct Component;

struct IEventOnEditable : virtual IEvent {

	enum State {
		Move,
		Resize,
		Both
	};

public:
	static void CallOnEditable(GameObject* go, bool and_childs = false, State __arg1__ = Both) {
		//GameObject::NeedDraw = true;
		Call<IEventOnEditable>(go, and_childs, [](GameObject*) {}, [](GameObject*) {}, [&](std::shared_ptr<IEventOnEditable> e) {e->OnEditable(__arg1__); });
	}

	static void CallOnEditableParent(GameObject* go, State __arg1__ = Both) {
		//Call<IEventOnEditable>(go, true, [&](IEventOnEditable* e) {e->OnEditableParent(__arg1__); });
	}

	static void CallOnEditableChildren(GameObject* go, State __arg1__ = Both) {
		//CallParent<IEventOnEditable>(go, [&](IEventOnEditable* e) {e->OnEditableChildren(__arg1__); });
	}

protected:
	virtual void OnEditable(State) {};
	virtual void OnEditableParent(State) {};
	virtual void OnEditableChildren(State) {};
};

struct VISUALIZER_DLL IEventStandart : virtual IEvent {
	static void CallFixedUpdate1FPS() {
		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->FixedUpdate1FPS(); });
	}
	static void CallFixedUpdate2FPS() {
		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->FixedUpdate2FPS(); });
	}
	static void CallFixedUpdate10FPS() {
		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->FixedUpdate10FPS(); });
	}
	static void CallFixedUpdate15FPS() {
		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->FixedUpdate15FPS(); });
	}
	static void CallFixedUpdate30FPS() {
		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->FixedUpdate30FPS(); });
	}

	static void CallUpdate() {}

	static void CallOnCreate() {
		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->OnCreate(); });
	}
	static void CallOnPostCreate() {
		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->OnPostCreate(); });
	}

	static void CallStart() {
		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->Start(); });
	}

	static void CallOnDrawEditor(GameObject* go = GameObject::GetRoot()) {
		//CallAll<IEventStandart>(go, true, [&](IEventStandart* e) {e->OnDrawEditor(); });
	}

	static void CallDraw() {
		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->OnDraw(); });
	}

protected:
	virtual void Start() {};
	virtual void Update() {};
	virtual void RUpdate() {};
	virtual void FixedUpdate1FPS() {};
	virtual void FixedUpdate2FPS() {};
	virtual void FixedUpdate10FPS() {};
	virtual void FixedUpdate15FPS() {};
	virtual void FixedUpdate30FPS() {};

	virtual void OnDrawEditor() {};
	virtual void OnDraw() {};
	virtual void OnCreate() {};
	virtual void OnPostCreate() {};
};

struct VISUALIZER_DLL IEventMouse : virtual IEvent {

	static void CallOnMouseMove() {} // Mmove, MenterObject, MleaveObject

	static void CallOnMouseWheel(Vector2 __arg1__) {}
	static bool NotInUsers(GameObject* go) { return false; }
	static void CallOnMousePress(MouseButton __arg1__){}
	static void CallOnMouseRelease(MouseButton __arg1__){}


	static void CallOnMouseEnterWindow() {
		//GameObject::NeedDraw = true;
		//CallR<IEventMouse>(GameObject::GetRoot(), true, [](IEventMouse* e) {e->OnMouseEnterWindow(); });
	}
	static void CallOnMouseLeaveWindow() {
		//GameObject::NeedDraw = true;
		//CallR<IEventMouse>(GameObject::GetRoot(), true, [](IEventMouse* e) {e->OnMouseLeaveWindow(); });
	}

	struct GrabData {
		Vector2 start_pos;
		Vector2 now_pos;
		Vector2 delta_frame;
	};

protected:
	/*
	PressOut
	DoubleClick
	*/
	virtual void OnMouseMove() {};
	virtual void OnMouseWheel(Vector2) {};
	virtual void OnMousePress(MouseButton) {};
	virtual void OnMouseRelease(MouseButton) {};
	virtual void OnMouseGrabObject(GrabData) {};
	virtual void OnMouseWheelObject(Vector2, size_t order) {};
	virtual void OnMousePressObject(MouseButton) {};
	virtual void OnMousePressOutObject(MouseButton) {};
	virtual void OnMouseReleaseObject(MouseButton) {};
	virtual void OnMouseEnterObject() {};
	virtual void OnMouseLeaveObject() {};
	virtual void OnMouseEnterWindow() {};
	virtual void OnMouseLeaveWindow() {};

	static inline std::vector<GameObject*> users;
	static inline size_t now_user{ 0 };
	static inline size_t selected_user{ 0 };
	static inline GrabData grabData{};
};

struct IEventKeyboard : virtual IEvent {

	static void CallOnKeyPress(GameObject* go, bool and_childs, sf::Event::KeyEvent __arg1__) {
		//GameObject::NeedDraw = true;
		//Call<IEventKeyboard>(go, and_childs, [&](IEventKeyboard* e) {e->OnKeyPress(__arg1__); });
	}
	static void CallOnKeyRelease(GameObject* go, bool and_childs, sf::Event::KeyEvent __arg1__) {
		//GameObject::NeedDraw = true;
		//Call<IEventKeyboard>(go, and_childs, [&](IEventKeyboard* e) {e->OnKeyRelease(__arg1__); });
	}
	static void CallOnTextEnter(GameObject* go, bool and_childs, sf::Event::TextEvent __arg1__) {
		//GameObject::NeedDraw = true;
		//Call<IEventKeyboard>(go, and_childs, [&](IEventKeyboard* e) {e->OnTextEnter(__arg1__); });
	}

protected:
	virtual void OnKeyPress(sf::Event::KeyEvent) {};
	virtual void OnKeyRelease(sf::Event::KeyEvent) {};
	virtual void OnTextEnter(sf::Event::TextEvent) {};
};
