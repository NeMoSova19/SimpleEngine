#pragma once
#include <Engine/Events/Events.hpp>

struct IEventStandard : virtual IEvent {
	static void CallFixedUpdate1FPS() {
		Call<IEventStandard>(GameObject::GetRoot(), true,
			[](std::shared_ptr<GameObject>) {},
			[](std::shared_ptr<GameObject>) {},
			[&](std::shared_ptr<IEventStandard> e) {e->FixedUpdate1FPS(); }
		);
	}
	static void CallFixedUpdate2FPS() {
		Call<IEventStandard>(GameObject::GetRoot(), true,
			[](std::shared_ptr<GameObject>) {},
			[](std::shared_ptr<GameObject>) {},
			[&](std::shared_ptr<IEventStandard> e) {e->FixedUpdate2FPS(); }
		);
	}
	static void CallFixedUpdate10FPS() {
		Call<IEventStandard>(GameObject::GetRoot(), true,
			[](std::shared_ptr<GameObject>) {},
			[](std::shared_ptr<GameObject>) {},
			[&](std::shared_ptr<IEventStandard> e) {e->FixedUpdate10FPS(); }
		);
	}
	static void CallFixedUpdate15FPS() {
		Call<IEventStandard>(GameObject::GetRoot(), true,
			[](std::shared_ptr<GameObject>) {},
			[](std::shared_ptr<GameObject>) {},
			[&](std::shared_ptr<IEventStandard> e) {e->FixedUpdate15FPS(); }
		);
	}
	static void CallFixedUpdate30FPS() {
		Call<IEventStandard>(GameObject::GetRoot(), true,
			[](std::shared_ptr<GameObject>) {},
			[](std::shared_ptr<GameObject>) {},
			[&](std::shared_ptr<IEventStandard> e) {e->FixedUpdate30FPS(); }
		);
	}

	static void CallUpdate();

	static void CallOnCreate() {
		Call<IEventStandard>(GameObject::GetRoot(), true,
			[](std::shared_ptr<GameObject>) {},
			[](std::shared_ptr<GameObject>) {},
			[&](std::shared_ptr<IEventStandard> e) {e->OnCreate(); }
		);
	}
	static void CallOnPostCreate() {
		Call<IEventStandard>(GameObject::GetRoot(), true,
			[](std::shared_ptr<GameObject>) {},
			[](std::shared_ptr<GameObject>) {},
			[&](std::shared_ptr<IEventStandard> e) {e->OnPostCreate(); }
		);
	}

	static void CallStart() {
		Call<IEventStandard>(GameObject::GetRoot(), true,
			[](std::shared_ptr<GameObject>) {},
			[](std::shared_ptr<GameObject>) {},
			[&](std::shared_ptr<IEventStandard> e) {e->Start(); }
		);
	}

	static void CallOnDrawEditor(std::shared_ptr<GameObject> go = GameObject::GetRoot()) {
		Call<IEventStandard>(go, true,
			[](std::shared_ptr<GameObject>) {},
			[](std::shared_ptr<GameObject>) {},
			[&](std::shared_ptr<IEventStandard> e) {e->OnDrawEditor(); }
		);
	}

	static void CallDraw() {
		Call<IEventStandard>(GameObject::GetRoot(), true,
			[](std::shared_ptr<GameObject>) {},
			[](std::shared_ptr<GameObject>) {},
			[&](std::shared_ptr<IEventStandard> e) {e->OnDraw(); }
		);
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