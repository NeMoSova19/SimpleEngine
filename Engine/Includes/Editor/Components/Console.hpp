#pragma once
#include <Engine/Core/Component.hpp>

struct Console : public virtual GraphicComponent {

	void OnGUI() override;

	EMPTYCLASSREGISTER(Console)
}; 