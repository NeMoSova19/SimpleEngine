#pragma once
#include <Engine/System/Component.hpp>

struct Console : public virtual GraphicComponent {

	void Awake() override {
		//IsActive = false;
	}

	void OnGUI() override;

	EMPTYCLASSREGISTER(Console)
};