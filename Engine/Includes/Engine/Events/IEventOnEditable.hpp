#pragma once
#include <Engine/Events/Events.hpp>

//struct IEventOnEditable : virtual IBaseEventHandler {
//
//	enum State {
//		Move,
//		Resize,
//		Both
//	};
//
//public:
//	static void CallOnEditable(std::shared_ptr<GameObject> go, bool and_childs = false, State __arg1__ = Both) {
//		//GameObject::NeedDraw = true;
//		Call<IEventOnEditable>(go, and_childs,
//			[](std::shared_ptr<GameObject>) {},
//			[](std::shared_ptr<GameObject>) {},
//			[&](std::shared_ptr<IEventOnEditable> e) { e->OnEditable(__arg1__); }
//		);
//	}
//
//	static void CallOnEditableParent(std::shared_ptr<GameObject> go, State __arg1__ = Both) {
//		//Call<IEventOnEditable>(go, true,
//		//	[](std::shared_ptr<GameObject>) {},
//		//	[](std::shared_ptr<GameObject>) {},
//		//	[&](std::shared_ptr<IEventOnEditable> e) { e->OnEditableParent(__arg1__); }
//		//);
//	}
//
//	static void CallOnEditableChildren(std::shared_ptr<GameObject> go, State __arg1__ = Both) {
//		//CallParent<IEventOnEditable>(go, [&](IEventOnEditable* e) {e->OnEditableChildren(__arg1__); });
//	}
//
//protected:
//	virtual void OnEditable(State) {};
//	virtual void OnEditableParent(State) {};
//	virtual void OnEditableChildren(State) {};
//};

struct ENGINE_API EditData : IBaseEventData {
	enum State {
		Move,
		Resize,
		Both
	} state;
};

struct ENGINE_API ITransformEditableHandler : virtual IBaseEventHandler {
	virtual void OnEditable(EditData) = 0;
};
struct ENGINE_API ITransformEditableParentHandler : virtual IBaseEventHandler {
	virtual void OnEditableParent(EditData) = 0;
};
struct ENGINE_API ITransformEditableChildrenHandler : virtual IBaseEventHandler {
	virtual void OnEditableChildren(EditData) = 0;
};