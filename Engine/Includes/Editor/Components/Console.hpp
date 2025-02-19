#pragma once
#include <Engine/System/Component.hpp>

struct Console : public virtual GraphicComponent {

	void OnGUI() override;

	EMPTYCLASSREGISTER(Console)
}; 