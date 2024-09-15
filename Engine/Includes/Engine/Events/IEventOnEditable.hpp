//#include <Engine/Events/Events.hpp>
//#include <Engine/System/SuperMouse.hpp>
//#include <Engine/System/Logger.hpp>
//#include <SFML/Window/Event.hpp>
//#include <typeinfo>
//#include <vector>
//#include <map>
//#include <Engine/Settings.hpp>
//
//
//
//struct EditorData {
//	static inline GameObject* selectedGO{ nullptr };
//};
//
//class SuperMouse;
//struct Component;
//
//struct IEventOnEditable : virtual IEvent {
//
//	enum State {
//		Move,
//		Resize,
//		Both
//	};
//
//public:
//	static void CallOnEditable(GameObject* go, bool and_childs = false, State __arg1__ = Both) {
//		//GameObject::NeedDraw = true;
//		Call<IEventOnEditable>(go, and_childs, [](GameObject*) {}, [](GameObject*) {}, [&](std::shared_ptr<IEventOnEditable> e) {e->OnEditable(__arg1__); });
//	}
//
//	static void CallOnEditableParent(GameObject* go, State __arg1__ = Both) {
//		//Call<IEventOnEditable>(go, true, [&](IEventOnEditable* e) {e->OnEditableParent(__arg1__); });
//	}
//
//	static void CallOnEditableChildren(GameObject* go, State __arg1__ = Both) {
//		//CallParent<IEventOnEditable>(go, [&](IEventOnEditable* e) {e->OnEditableChildren(__arg1__); });
//	}
//
//protected:
//	virtual void OnEditable(State) {};
//	virtual void OnEditableParent(State) {};
//	virtual void OnEditableChildren(State) {};
//};
//
//struct VISUALIZER_DLL IEventStandart : virtual IEvent {
//	static void CallFixedUpdate1FPS() {
//		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->FixedUpdate1FPS(); });
//	}
//	static void CallFixedUpdate2FPS() {
//		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->FixedUpdate2FPS(); });
//	}
//	static void CallFixedUpdate10FPS() {
//		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->FixedUpdate10FPS(); });
//	}
//	static void CallFixedUpdate15FPS() {
//		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->FixedUpdate15FPS(); });
//	}
//	static void CallFixedUpdate30FPS() {
//		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->FixedUpdate30FPS(); });
//	}
//
//	static void CallUpdate();
//
//	static void CallOnCreate() {
//		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->OnCreate(); });
//	}
//	static void CallOnPostCreate() {
//		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->OnPostCreate(); });
//	}
//
//	static void CallStart() {
//		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->Start(); });
//	}
//
//	static void CallOnDrawEditor(GameObject* go = GameObject::GetRoot()) {
//		//CallAll<IEventStandart>(go, true, [&](IEventStandart* e) {e->OnDrawEditor(); });
//	}
//
//	static void CallDraw() {
//		//Call<IEventStandart>(GameObject::GetRoot(), true, [&](IEventStandart* e) {e->OnDraw(); });
//	}
//
//protected:
//	virtual void Start() {};
//	virtual void Update() {};
//	virtual void RUpdate() {};
//	virtual void FixedUpdate1FPS() {};
//	virtual void FixedUpdate2FPS() {};
//	virtual void FixedUpdate10FPS() {};
//	virtual void FixedUpdate15FPS() {};
//	virtual void FixedUpdate30FPS() {};
//
//	virtual void OnDrawEditor() {};
//	virtual void OnDraw() {};
//	virtual void OnCreate() {};
//	virtual void OnPostCreate() {};
//};
//
//struct VISUALIZER_DLL IEventMouse : virtual IEvent {
//
//	static void CallOnMouseMove(); // Mmove, MenterObject, MleaveObject
//
//	static void CallOnMouseWheel(Vector2 __arg1__);
//	static bool NotInUsers(GameObject* go);
//	static void CallOnMousePress(MouseButton __arg1__);
//	static void CallOnMouseRelease(MouseButton __arg1__);
//
//
//	static void CallOnMouseEnterWindow() {
//		//GameObject::NeedDraw = true;
//		//CallR<IEventMouse>(GameObject::GetRoot(), true, [](IEventMouse* e) {e->OnMouseEnterWindow(); });
//	}
//	static void CallOnMouseLeaveWindow() {
//		//GameObject::NeedDraw = true;
//		//CallR<IEventMouse>(GameObject::GetRoot(), true, [](IEventMouse* e) {e->OnMouseLeaveWindow(); });
//	}
//
//	struct GrabData {
//		Vector2 start_pos;
//		Vector2 now_pos;
//		Vector2 delta_frame;
//	};
//
//protected:
//	/*
//	PressOut
//	DoubleClick
//	*/
//	virtual void OnMouseMove() {};
//	virtual void OnMouseWheel(Vector2) {};
//	virtual void OnMousePress(MouseButton) {};
//	virtual void OnMouseRelease(MouseButton) {};
//	virtual void OnMouseGrabObject(GrabData) {};
//	virtual void OnMouseWheelObject(Vector2, size_t order) {};
//	virtual void OnMousePressObject(MouseButton) {};
//	virtual void OnMousePressOutObject(MouseButton) {};
//	virtual void OnMouseReleaseObject(MouseButton) {};
//	virtual void OnMouseEnterObject() {};
//	virtual void OnMouseLeaveObject() {};
//	virtual void OnMouseEnterWindow() {};
//	virtual void OnMouseLeaveWindow() {};
//
//	static inline std::vector<GameObject*> users;
//	static inline size_t now_user{ 0 };
//	static inline size_t selected_user{ 0 };
//	static inline GrabData grabData{};
//};
//
//struct IEventKeyboard : virtual IEvent {
//
//	static void CallOnKeyPress(GameObject* go, bool and_childs, sf::Event::KeyEvent __arg1__) {
//		//GameObject::NeedDraw = true;
//		//Call<IEventKeyboard>(go, and_childs, [&](IEventKeyboard* e) {e->OnKeyPress(__arg1__); });
//	}
//	static void CallOnKeyRelease(GameObject* go, bool and_childs, sf::Event::KeyEvent __arg1__) {
//		//GameObject::NeedDraw = true;
//		//Call<IEventKeyboard>(go, and_childs, [&](IEventKeyboard* e) {e->OnKeyRelease(__arg1__); });
//	}
//	static void CallOnTextEnter(GameObject* go, bool and_childs, sf::Event::TextEvent __arg1__) {
//		//GameObject::NeedDraw = true;
//		//Call<IEventKeyboard>(go, and_childs, [&](IEventKeyboard* e) {e->OnTextEnter(__arg1__); });
//	}
//
//protected:
//	virtual void OnKeyPress(sf::Event::KeyEvent) {};
//	virtual void OnKeyRelease(sf::Event::KeyEvent) {};
//	virtual void OnTextEnter(sf::Event::TextEvent) {};
//};
