#pragma once
#include <Engine/Components/2D/Drawers.hpp>

struct Console : virtual Component, virtual GraphicBase {

	void Awake() override {
		IsActive = false;
	}

	void OnGUI() override;

};