#pragma once
#include <Engine/System/Component.hpp>

struct SelecterGUI : public virtual GraphicComponent {

	void Awake() override;

	void OnGUI() override;

};

