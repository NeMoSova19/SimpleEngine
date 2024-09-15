#pragma once
//#include <Engine/System/GameObject.hpp>
//#include <Engine/MST/Bridge.hpp>
//#include <Engine/MST/Iterator.hpp>
#include <Engine/MST/MST.hpp>
#include <Engine/Events/IEventStandard.hpp>

struct GameObject;


struct Component : IEventStandard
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

