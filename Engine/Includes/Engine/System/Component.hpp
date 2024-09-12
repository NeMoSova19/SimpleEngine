#pragma once
//#include <Engine/System/GameObject.hpp>
//#include <Engine/MST/Bridge.hpp>
//#include <Engine/MST/Iterator.hpp>
#include <Engine/MST/MST.hpp>
#include <Engine/System/Events.hpp>

struct GameObject;



struct Component: public IEventStandart
{
	//Component(const Component&) = delete;
	//Component& operator=(const Component&) = delete;
	//Component() = default;

	bool IsActive{ true };
	GameObject* gameObject{nullptr};
	friend struct GameObject;

	virtual ~Component() {}; 
	bool GetActive() { return IsActive; }
	void SetActive(bool b) { IsActive = b; }

protected:
	virtual void OnDelete() {};
};

